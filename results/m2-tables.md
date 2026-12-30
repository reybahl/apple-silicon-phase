# Raw-run checks

First table uses median B/A wall time. The last two columns count correct cells under the frozen proxy. The nine- and eight-slot always-slow baselines score 100/135 and 60/80.

| Job | Demo 90 | Demo 95 | Strict 90 | Strict 95 | Strict 9000 | Strict 9005 | /135 | /80 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| local | 3.7970 | 0.2546 | 3.7942 | 1.0000 | 3.7770 | 0.2559 | 135 | — |
| measurements-macos-15-1 | 0.9996 | 1.0004 | 1.0000 | 1.0075 | 0.9991 | 1.0041 | 93 | — |
| measurements-macos-26-1 | 0.9991 | 1.0009 | 0.9985 | 1.0007 | 1.0000 | 1.0000 | 93 | — |
| measurements-macos-26-2 | 1.0020 | 1.0002 | 1.0022 | 1.0002 | 1.0019 | 1.0005 | 93 | — |
| m2/local | 3.7973 | 0.2544 | 3.7969 | 0.2546 | 3.7738 | 0.2560 | 135 | 60 |
| m2/measurements-macos-15-1 | 0.9982 | 0.9998 | 0.9865 | 1.0071 | 0.9851 | 1.0009 | 93 | 60 |
| m2/measurements-macos-26-1 | 1.0008 | 1.0008 | 0.9992 | 0.9996 | 0.9998 | 1.0006 | 93 | 47 |
| final/local | 3.7951 | 0.2543 | 3.7946 | 0.2545 | 3.7737 | 0.2558 | 135 | 60 |
| final/measurements-macos-15-1 | 1.0000 | 1.0070 | 0.9996 | 1.0004 | 1.0004 | 1.0065 | 93 | 52 |
| final/measurements-macos-26-1 | 1.0000 | 1.0006 | 0.9991 | 1.0004 | 0.9996 | 1.0004 | 93 | 52 |

## Fresh confirmation

Here ratios are A/B so a large value indicates the predicted advantage of selector 3. Quartiles use linear interpolation. Each row uses 240 balanced pairs.

| Job | Test | A µs | B µs | A/B median [Q1, Q3] | >2× | <0.5× |
|---|---|---:|---:|---:|---:|---:|
| local | primary | 49.708 | 49.6875 | 1.000 [0.998, 1.002] | 1 | 1 |
| local | plus2 | 54.854 | 54.8125 | 1.000 [0.996, 1.005] | 1 | 1 |
| local | plus8000 | 55.25 | 55.291 | 1.000 [0.998, 1.011] | 0 | 0 |
| local | reg | 18.375 | 18.375 | 1.000 [0.998, 1.002] | 1 | 1 |
| local | narrow | 72.4375 | 72.3545 | 1.000 [0.990, 1.042] | 0 | 0 |
| local | nine | 66.3125 | 67.25 | 1.000 [0.996, 1.001] | 0 | 0 |
| local | ten | 55.0 | 55.0 | 1.000 [0.998, 1.002] | 0 | 0 |
| measurements-macos-15-1 | primary | 78.083 | 19.875 | 3.929 [3.884, 3.937] | 205 | 0 |
| measurements-macos-15-1 | plus2 | 19.875 | 77.2705 | 0.342 [0.257, 1.000] | 5 | 126 |
| measurements-macos-15-1 | plus8000 | 75.125 | 19.334 | 3.886 [2.183, 3.890] | 184 | 0 |
| measurements-macos-15-1 | reg | 18.917 | 18.917 | 1.000 [0.998, 1.002] | 0 | 0 |
| measurements-macos-15-1 | narrow | 76.1045 | 75.979 | 1.019 [1.006, 1.020] | 0 | 0 |
| measurements-macos-15-1 | nine | 51.5 | 52.041 | 0.990 [0.988, 0.990] | 0 | 0 |
| measurements-macos-15-1 | ten | 60.459 | 57.0 | 1.061 [1.060, 1.312] | 0 | 0 |
| measurements-macos-26-1 | primary | 78.0625 | 51.6045 | 1.598 [1.099, 3.878] | 108 | 0 |
| measurements-macos-26-1 | plus2 | 36.2295 | 71.3545 | 0.979 [0.399, 1.060] | 27 | 65 |
| measurements-macos-26-1 | plus8000 | 78.375 | 60.0 | 1.345 [1.064, 3.812] | 91 | 0 |
| measurements-macos-26-1 | reg | 19.75 | 19.791 | 1.000 [0.994, 1.002] | 0 | 0 |
| measurements-macos-26-1 | narrow | 78.0625 | 76.708 | 1.007 [0.984, 1.027] | 0 | 0 |
| measurements-macos-26-1 | nine | 56.646 | 56.375 | 0.999 [0.951, 1.049] | 0 | 0 |
| measurements-macos-26-1 | ten | 56.8125 | 52.2705 | 1.039 [0.956, 1.150] | 0 | 0 |

## Disassembly

* final/local loop: add x13, x13, #0x1 / add x14, x14, x13 / subs x0, x0, #0x1 / str x14, [x1] / nop / nop / ldr x13, [x1] / b.ne -7
* final/measurements-macos-15-1 loop: add x13, x13, #0x1 / add x14, x14, x13 / subs x0, x0, #0x1 / str x14, [x1] / nop / nop / ldr x13, [x1] / b.ne -7
* final/measurements-macos-26-1 loop: add x13, x13, #0x1 / add x14, x14, x13 / subs x0, x0, #0x1 / str x14, [x1] / nop / nop / ldr x13, [x1] / b.ne -7
