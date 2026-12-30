#include <pthread/qos.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/sysctl.h>
#include <time.h>

typedef uint64_t U;

extern int thread_selfcounts(uint32_t, void *, size_t);
extern U probe(U n, U *cell, U side, U seed);

#ifndef FILL
#define FILL 90
#endif
#ifndef SEP
#define SEP "isb"
#endif
#ifndef END
#define END ""
#endif
#define STR1(x) #x
#define STR(x) STR1(x)

__asm__(
    ".text\n"
    ".p2align 8\n"
    ".globl _probe\n"
    "_probe:\n"
    "  cbnz x2, 1f\n"
    "  nop\n"
    "1: " SEP "\n"
    "  adr x4, 2f\n"
    "  sub x4, x4, x2, lsl #2\n"
    "  br x4\n"
    ".p2align 7\n"
    "  nop\n"
    "2: mov x4, #0\n"
    "  subs x2, xzr, xzr\n"
    "  .rept " STR(FILL) "\n"
    "  nop\n"
    "  .endr\n"
    END "\n"
    "  mov x13, x3\n"
    "  mov x14, x3\n"
    "  mov x8, x3\n"
    "3: add x13, x13, #1\n"
    "  add x14, x14, x13\n"
    "  sub x0, x0, #1\n"
    "  str x14, [x1]\n"
    "  cmp x0, #0\n"
    "  add x8, x8, x14\n"
    "  add x8, x8, x14\n"
    "  ldr x13, [x1]\n"
    "  b.ne 3b\n"
    "  eor x0, x13, x14\n"
    "  eor x0, x0, x8\n"
    "  ret\n");

typedef struct {
  U ins;
  U cyc;
} Count;

typedef struct {
  Count cpu[2];
  U result;
} Sample;

static _Alignas(16384) U mem[1024];
static U rng = 713187;

static U random64(void) {
  rng ^= rng << 13;
  rng ^= rng >> 7;
  return rng ^= rng << 17;
}

static U now(void) {
  struct timespec t;
  clock_gettime(CLOCK_MONOTONIC_RAW, &t);
  return (U)t.tv_sec * 1000000000ULL + (U)t.tv_nsec;
}

__attribute__((noinline)) static Sample measure(U n, U side) {
  Count a[2];
  Count b[2];
  mem[8] = 45;
  if (thread_selfcounts(2, a, sizeof a)) {
    fprintf(stderr, "thread_selfcounts failed\n");
    exit(2);
  }
  U y = probe(n, mem + 8, side, 71385);
  if (thread_selfcounts(2, b, sizeof b)) {
    fprintf(stderr, "thread_selfcounts failed\n");
    exit(2);
  }
  for (int i = 0; i < 2; i++) {
    b[i].ins -= a[i].ins;
    b[i].cyc -= a[i].cyc;
  }
  return (Sample){{b[0], b[1]}, y};
}

static int cmp(const void *x, const void *y) {
  U a = *(const U *)x;
  U b = *(const U *)y;
  return (a > b) - (a < b);
}

int main(int argc, char **argv) {
  U n = argc > 1 ? strtoull(argv[1], 0, 0) : 65536;
  if (!n) return 1;

  int levels = 0;
  size_t lsz = sizeof levels;
  if (sysctlbyname("hw.nperflevels", &levels, &lsz, NULL, 0) || levels != 2) {
    fprintf(stderr,
            "requires 2 CPU performance levels (found %d; VMs typically expose 1)\n",
            levels);
    return 2;
  }

  int e = argc > 2 && argv[2][0] == 'E';
  if (pthread_set_qos_class_self_np(
          e ? QOS_CLASS_BACKGROUND : QOS_CLASS_USER_INTERACTIVE, 0)) {
    fprintf(stderr, "pthread_set_qos_class_self_np failed\n");
    return 2;
  }

  Count probe_c[2];
  if (thread_selfcounts(2, probe_c, sizeof probe_c)) {
    fprintf(stderr, "thread_selfcounts unavailable on this OS/VM\n");
    return 2;
  }

  U t = now();
  while (now() - t < 250000000ULL) random64();

  enum { N = 200 };
  int order[N];
  int accepted = 0;
  U counts[2][N];
  U insns[2][N];
  Sample samples[N][2];

  for (int i = 0; i < N; i++) {
    int j = (int)(random64() % (U)(i + 1));
    order[i] = i & 1;
    int k = order[j];
    order[j] = order[i];
    order[i] = k;
  }

  for (int j = -12; j < N; j++) {
    int f = j < 0 ? (j & 1) : order[j];
    Sample s[2];
    for (int i = f, h = 0; h < 2; h++, i ^= 1) {
      s[i] = measure(n, (U)i);
    }
    if (s[0].result != s[1].result) abort();
    if (j < 0) continue;
    for (int i = 0; i < 2; i++) samples[j][i] = s[i];
    if (!s[0].cpu[e].cyc || !s[1].cpu[e].cyc ||
        s[0].cpu[1 - e].cyc || s[1].cpu[1 - e].cyc) {
      continue;
    }
    for (int i = 0; i < 2; i++) {
      counts[i][accepted] = s[i].cpu[e].cyc;
      insns[i][accepted] = s[i].cpu[e].ins;
    }
    accepted++;
  }

  if (argc > 3) {
    puts("pair,first,n,aPi,aPc,aEi,aEc,bPi,bPc,bEi,bEc");
    for (int j = 0; j < N; j++) {
      printf("%d,%d,%llu", j, order[j], n);
      for (int i = 0; i < 2; i++) {
        for (int c = 0; c < 2; c++) {
          Count v = samples[j][i].cpu[c];
          printf(",%llu,%llu", v.ins, v.cyc);
        }
      }
      puts("");
    }
  }

  fprintf(stderr, "%s %llu iterations, %d/%d pairs on %c\n",
          argv[0], n, accepted, N, e ? 'E' : 'P');
  if (!accepted) return 2;

  for (int i = 0; i < 2; i++) {
    qsort(counts[i], (size_t)accepted, sizeof(U), cmp);
    qsort(insns[i], (size_t)accepted, sizeof(U), cmp);
    fprintf(stderr, "NOP %s barrier: %.3f cycles/iteration (median %llu insns)\n",
            i ? "after" : "before",
            (double)counts[i][accepted / 2] / (double)n,
            insns[i][accepted / 2]);
  }
  return 0;
}
