CMD    = g++
FLAGS  = -std=c++17 -O2 -Wall -Wextra -Wshadow
PYTHON = python3

all: bigint_cli test_bigint bench

bigint.o: bigint.cpp bigint.hpp
	$(CMD) $(FLAGS) -c bigint.cpp

bigint_cli: main_cli.cpp bigint.o bigint.hpp
	$(CMD) $(FLAGS) -o $@ main_cli.cpp bigint.o

test_bigint: test_bigint.cpp bigint.o bigint.hpp
	$(CMD) $(FLAGS) -o $@ test_bigint.cpp bigint.o

bench: bench.cpp bigint.o bigint.hpp
	$(CMD) $(FLAGS) -o $@ bench.cpp bigint.o

# unit tests with known values
# random cross-check against Python
test: test_bigint bigint_cli
	./test_bigint
	$(PYTHON) check_python.py ./bigint_cli

# performance comparison
perf: bench
	$(PYTHON) gen_inputs.py
	./bench
	$(PYTHON) bench_python.py

clean:
	rm -f *.o bigint_cli test_bigint bench bench_inputs_*.txt

.PHONY: all test perf clean
