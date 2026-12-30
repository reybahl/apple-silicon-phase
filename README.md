# apple-silicon-phase

Reproducer and recorded results for execution-history timing splits on Apple Silicon P-cores.

## Quickstart

Requires an Apple Silicon Mac on macOS with Command Line Tools and two CPU performance levels (`hw.nperflevels == 2`). Uses Darwin's private `thread_selfcounts` SPI.

```sh
clang -O3 demo.c -o demo
./demo

clang -O3 -DFILL=95 demo.c -o flip
./flip

clang -O3 -DFILL=9000 demo.c -o demo9000
./demo9000

./demo 65536 E
```

For raw CSV output:

```sh
./demo 65536 P csv > out.csv
```

The compact `demo.c` leaves the selector value live in `x20`. The strict, register-scrubbed version is under `strict/`:

```sh
clang -O3 -mcpu=native strict/m9000.s strict/strict.c -o strict-probe
./strict-probe P 65536 240 1781 1 > run.csv
```

## Results

| Run | Fast | Slow | Ratio |
| --- | ---: | ---: | ---: |
| M3 Pro (`main1`–`main3`, 651/720 P pairs) | 2.13 cyc/iter | 8.03 cyc/iter | 3.765x |
| M3 Pro (`mainE1`–`mainE3`, 360/360 E pairs) | 7.12 cyc/iter | 7.12 cyc/iter | 1.000x |
| M3 Pro (`FILL=9005`, reversed) | 2.06 cyc/iter | 8.03 cyc/iter | 0.257x |
| M3 Pro 15×9 phase panel (3 runs) | 134/135 each | — | 402/405 |
| M3 Pro sliding barrier (`iflush0..8`, `dflush0..8`) | — | — | 36/36 |
| M2 Pro VM (`final/`, 8-instr unified rule) | — | — | 88/88 × 2 |

Full tables and raw CSVs are in [results/](results/):
- [results/m3-tables.md](results/m3-tables.md)
- [results/m2-tables.md](results/m2-tables.md)
- [results/data/](results/data/)
- [strict/disasm.txt](strict/disasm.txt) and [strict/registers.txt](strict/registers.txt)

## Predictions

| Chip | P-core width | 9-instruction loop | Predicted split loop |
| --- | ---: | --- | --- |
| M1 | 8 | Ties (~5.0 cyc/iter) | 8 instructions |
| M2 | 8 | Ties (VM) | 8 instructions (VM) |
| M3 | 9 | Splits (measured) | Ties (measured) |
| M4 / M5 | 10 | Ties (~5.6 cyc/iter) | 10 instructions (+1 `nop` inside loop) |
| E-cores | — | Ties (1.00x) | Ties (1.00x) |
