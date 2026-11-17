# Assignment 5: Big Integers
### Author: William Disman

**Programming Language:** C++17 - compiled with g++ 13.3.0

**Test Dependencies:** Python 3.12.3, GNU Make 4.3

Python is utilized for cross-checking and performance comparison. GNU Make is utilized to simplify running the tests with both languages.


## Build

```
make all
```

## Run The Tests

```
make test
```

Runs `./test_bigint` (unit tests) and `python3 check_python.py ./bigint_cli` (comparison with Python).

## Run The Performance Evaluation

```
make perf
```

Generates the inputs (`python3 gen_inputs.py`), then runs `./bench` (C++), and `python3 bench_python.py` (Python) on the same inputs.

## Clean

```
make clean
```
