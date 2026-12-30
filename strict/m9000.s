.text
.p2align 8
.globl _probe
_probe:
sub sp,sp,#192
stp x19,x20,[sp,#0]
stp x21,x22,[sp,#16]
stp x23,x24,[sp,#32]
stp x25,x26,[sp,#48]
stp x27,x28,[sp,#64]
stp d8,d9,[sp,#80]
stp d10,d11,[sp,#96]
stp d12,d13,[sp,#112]
stp d14,d15,[sp,#128]
mrs x12,fpcr
mrs x13,fpsr
stp x12,x13,[sp,#144]
msr fpcr,xzr
msr fpsr,xzr
mov x5,#0
mov x6,#0
mov x7,#0
mov x8,#0
mov x9,#0
mov x10,#0
mov x11,#0
mov x12,#0
mov x13,#0
mov x14,#0
mov x15,#0
mov x16,#0
mov x17,#0
mov x19,#0
mov x20,#0
mov x21,#0
mov x22,#0
mov x23,#0
mov x24,#0
mov x25,#0
mov x26,#0
mov x27,#0
mov x28,#0
movi v0.16b,#0
movi v1.16b,#0
movi v2.16b,#0
movi v3.16b,#0
movi v4.16b,#0
movi v5.16b,#0
movi v6.16b,#0
movi v7.16b,#0
movi v8.16b,#0
movi v9.16b,#0
movi v10.16b,#0
movi v11.16b,#0
movi v12.16b,#0
movi v13.16b,#0
movi v14.16b,#0
movi v15.16b,#0
movi v16.16b,#0
movi v17.16b,#0
movi v18.16b,#0
movi v19.16b,#0
movi v20.16b,#0
movi v21.16b,#0
movi v22.16b,#0
movi v23.16b,#0
movi v24.16b,#0
movi v25.16b,#0
movi v26.16b,#0
movi v27.16b,#0
movi v28.16b,#0
movi v29.16b,#0
movi v30.16b,#0
movi v31.16b,#0
cbnz x2,Lpre
nop
Lpre:
isb
adr x4,Ljoin
sub x4,x4,x2,lsl #2
br x4
.p2align 7
nop
Ljoin:
mov x4,#0
subs x2,xzr,xzr
.rept 9000
nop
.endr
mov x13,x3
mov x14,x3
mov x8,x3
Lloop:
add x13,x13,#1
add x14,x14,x13
sub x0,x0,#1
str x14,[x1]
cmp x0,#0
add x8,x8,x14
add x8,x8,x14
ldr x13,[x1]
b.ne Lloop
eor x0,x13,x14
eor x0,x0,x8
ldp x12,x13,[sp,#144]
msr fpcr,x12
msr fpsr,x13
ldp d8,d9,[sp,#80]
ldp d10,d11,[sp,#96]
ldp d12,d13,[sp,#112]
ldp d14,d15,[sp,#128]
ldp x19,x20,[sp,#0]
ldp x21,x22,[sp,#16]
ldp x23,x24,[sp,#32]
ldp x25,x26,[sp,#48]
ldp x27,x28,[sp,#64]
add sp,sp,#192
ret
