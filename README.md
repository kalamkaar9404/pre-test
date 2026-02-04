# WasmEdge Pre-Test Implementation
This repository contains my submission for the WasmEdge LFX Mentorship pre-test. It covers two main tasks: running a Python script in WasmEdge and building a C++ application that links multiple WASM modules using the WasmEdge C API.

## Task 1:

### The Logic
I processed the string `"111BBBccc!@#$^*"` using the following logic:
* **Digits (1)**: Added directly → `1 + 1 + 1 = 3`
* **Uppercase (B)**: 2nd letter of alphabet $\times$ 10000 → `20,000` each. Total for 'BBB' = `60,000`
* **Lowercase (c)**: 3rd letter of alphabet $\times$ 100 → `300` each. Total for 'ccc' = `900`
* **Special Chars (!@#$^* )**: Flat value of 10,000 each. Total for 6 chars = `60,000`

**Total Calculation:** $3 + 60,000 + 900 + 60,000 = \mathbf{120,903}$

### Execution Steps
1.  I placed the `python.wasm` runtime and my `pre_test.py` script in the same directory.
2.  I mapped the current directory (`.`) to the runtime using the `--dir` flag.
3.  Command run:
    ```powershell
    wasmedge --dir .:. python.wasm pre_test.py
    ```

## Results

### 1.Pre-test 1:

![Python Pre-test Results](https://github.com/kalamkaar9404/pre-test/blob/pre-test/ans1.png)

---

## Task 2:
For the second task, I created a C++ host application (`res.cpp`) that uses the **WasmEdge C API** to link two separate modules:
1.  **`lib.wasm`**: Contains the basic math functions (exported as `add`).
2.  **`calc.wasm`**: Imports `add` from `lib` and performs a "square" operation.

**Step 1: Compilation**
I compiled the code using `g++`, linking against the WasmEdge library and pointing to the SDK include/lib paths:
```powershell
g++ res.cpp -o app.exe -I SDK\include -L SDK\lib -lwasmedge
```
**Step 2: Execution**
```powershell
.\app.exe
```
**Step 3 :Testing the Logic**
The logic implemented is $(a + b)^2$. I tested this with several input pairs to verify:
Test 1: Inputs 4 and 5 Calculation: $(5 + 7)^2 = 12^2 = 144$
Test 2: Inputs 3 and 4 Calculation: $(11 + 3)^2 = 14^2 = 196$
## Results


### 2.Pre-test 2:
![C++ C API Results](https://github.com/kalamkaar9404/pre-test/blob/pre-test/ans2.png)
