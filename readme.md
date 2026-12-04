# Acceleration Calculator: One liner in C but 20 lines in Assembly

## Overview

Given an initial velocity ($v_i$) in $\text{km/h}$, a final velocity ($v_f$) in $\text{km/h}$, and a time interval ($t$) in seconds, the program computes the acceleration ($a$) in $\text{m/s}^2$, rounded to the nearest integer

### Implementations
* **C (`86toCPROJCanosoM.c`):** Computes the formula inline inside the benchmark loop using standard floating-point arithmetic and `lrint()` from `<math.h>` for rounding.
* **x86-64 Assembly (`86toCPROJCanosoM.asm`):** Implements `calculate_acceleration` following what is listed on the slides for param1, param2, etc... (`xmm0` = $v_i$, `xmm1` = $v_f$, `xmm2` = $t$, return value in `RAX`).

---

## Correctness Verification

Both implementations were tested against identical randomly generated datasets (seeded with `1`) across all row sizes up to 10,000,000 rows using `memcmp`.

* **10 to 10,000,000 Rows:** All correctness checks **PASSED**.

---

## Execution Time Results

Each input size was executed for **50 runs**, and the average execution time was measured in milliseconds (ms) using  `QueryPerformanceCounter`.

| Rows | Average Time (ASM) | Average Time (C) | Time Difference (C - ASM) 
| :--- | :---: | :---: | :---: |
| **10** | 0.000056 ms | 0.004538 ms | 0.004482 ms
| **100** | 0.000302 ms | 0.000510 ms | 0.000208 ms
| **1,000** | 0.005356 ms | 0.007768 ms | 0.002412 ms 
| **10,000** | 0.034558 ms | 0.063976 ms | 0.029418 ms 
| **100,000** | 0.282370 ms | 0.470444 ms | 0.188074 ms 
| **1,000,000** | 3.609214 ms | 5.317216 ms | 1.708002 ms 
| **5,000,000** | 20.436252 ms | 28.764054 ms | 8.327802 ms 
| **7,500,000** | 34.537226 ms | 55.165860 ms | 20.628634 ms
| **10,000,000** | 34.142828 ms | 53.647714 ms | 19.504886 ms

---

## Performance Analysis

1. **Consistent x86-64 Assembly Advantage:**
   Across all tested dataset sizes, the x86-64 Assembly implementation consistently outperforms the C implementation. 

2. **Why Assembly is Faster Here:**
   * **Minimal Instruction Overhead:** The Assembly  program executes only 5 core arithmetic/conversion instructions (`VSUBSD`, `MULSD`, `DIVSD`, `DIVSD`, `CVTSD2SI`) directly in XMM registers without extra overhead from importing external functions, calling external functions, and utilizing a compiler (albeit an assembler for ASM).
   * **Hardware Rounding vs. Library Call:** The C implementation relies on `lrint()`, which introduces function call overhead. The Assembly version directly uses the hardware `CVTSD2SI` instruction.

---

## Build & Run

### Prerequisites
* **Visual Studio** (MSVC x64 toolset)
* **NASM** (configured as a custom build step for `86toCPROJCanosoM.asm` using `nasm -f win64 86toCPROJCanosoM.asm`)

### Steps
1. Open `Project1.vcxproj` in Visual Studio.
2. Select the **x64** platform configuration.
3. Build and run the project to view the correctness checks and execution time benchmarks in the console.

---

## Limitations of the Analysis

### 10-Row Dataset Outlier

The 10-row dataset exhibits a disproportionately large performance gap between C and Assembly compared to larger input sizes.

### 10,000,000-Row Dataset Anomaly

Across repeated test executions, the 10,000,000-row dataset consistently completed in less time than the 7,500,000-row dataset for both implementations. 