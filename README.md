# Big Integer Type in C++
![Course: Intro to Cryptography](https://img.shields.io/badge/Course-Intro%20to%20Cryptography-gold?style=flat-square)
![Python Version](https://img.shields.io/python/required-version-toml?tomlFilePath=https%3A%2F%2Fraw.githubusercontent.com%2Fwdiz25%2Fbig_integers%2Fmain%2Fpyproject.toml&style=flat-square)
![C++ 17](https://img.shields.io/badge/C%2B%2B-17-purple?style=flat-square)

This project implements a fixed-size 2048-bit unsigned integer type in C++ with hex parsing and overflow-checked multiplication. 2048 bits is the size of an RSA modulus. Correctness is verified with unit checks and randomized cross-checks against Python. The performance of the implementation is benchmarked against Python's built-in integers. See [analysis](ANALYSIS.md) for design decisions and results.

## Usage

This project is designed to run on Linux and requires g++, make, and uv. On Windows, a WSL2 environment is the preferred method to run the program.

### Build
```
make all
```

### Run The Tests
```
make test
```

### Run The Performance Evaluation
```
make perf
```

### Clean
```
make clean
```