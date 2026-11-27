## This is Laraib's and Rishayal's Discrete Structures projects.
Stay tuned, We are working on it!!!!! 
# RSA Encryption and Decryption Project

## Overview

This project implements the RSA public-key cryptosystem using C++17.

It includes:
- Modular multiplication using repeated doubling.
- Modular exponentiation using repeated squaring.
- GCD and Extended Euclidean Algorithm.
- Modular inverse calculation.
- Prime number checking.
- RSA key generation.
- Integer block encryption and decryption.
- Text encryption and decryption.
- Automated test cases.
- Interactive RSA demonstration.

## Project Files

| File | Description |
|---|---|
| `rsa.h` | Function declarations and required definitions |
| `rsa.cpp` | RSA function implementations |
| `test_rsa.cpp` | Automated tests for RSA functions |
| `demo.cpp` | Interactive RSA demonstration |

## Requirements

- Windows
- Visual Studio Code 2022
- Microsoft Visual C++ Compiler (MSVC)
- C++17 support

**Compiler used:** Microsoft C/C++ Optimizing Compiler 19.44.35217 (x86).

## How to Compile and Run

### Step 1: Open Developer PowerShell

Open **Developer PowerShell for VS 2022** from the Windows Start menu.

Navigate to the project directory:

```powershell
<!-- for rishayal's laptop. -->
cd "C:\Users\Al Aziz Tech\Documents\GitHub\Laraib-and-Rishayal-s-RSA" 
```

### Step 2: Compile and Run Tests

Compile the RSA implementation with the test file:

```powershell
cl /EHsc /std:c++17 rsa.cpp test_rsa.cpp /Fe:test_rsa.exe
```

Run the tests:

```powershell
.\test_rsa.exe
```

Expected output:

```text
All tests passed
```

### Step 3: Compile and Run the Demo

Compile the RSA implementation with the demo file:

```powershell
cl /EHsc /std:c++17 rsa.cpp demo.cpp /Fe:demo.exe
```

Run the demo:

```powershell
.\demo.exe
```

### Important

The test program and demo program must be compiled separately because both files contain their own `main()` function.

## Sample Demo Input

You can use the following values to test the program:

| Input | Value |
|---|---:|
| Prime number p | 43 |
| Prime number q | 59 |
| Public exponent e | 13 |
| Message | HELLO |

Expected RSA values:

- Modulus (n): 2537
- Euler's Totient (φ): 2436
- Private exponent (d): 937
- Block size: 2

The program converts messages to uppercase, removes non-alphabetic characters, and adds `X` padding when required.

For example, `HELLO` becomes `HELLOX` before encryption.

## we are still working on it!!! and its not done yett :/