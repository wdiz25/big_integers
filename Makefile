CMD    = g++
FLAGS  = -std=c++17 -O2 -Wall -Wextra -Wshadow
PYTHON = uv run

all: bigint_cli test_bigint bench

bigint.o: bigint.cpp bigint.hpp
	$(CMD) $(FLAGS) -c bigint.cpp

bigint_cli: main_cli.cpp bigint.o bigint.hpp
	$(CMD) $(FLAGS) -o bigint_cli.out main_cli.cpp bigint.o

test_bigint: test_bigint.cpp bigint.o bigint.hpp
	$(CMD) $(FLAGS) -o test_bigint.out test_bigint.cpp bigint.o

bench: bench.cpp bigint.o bigint.hpp
	$(CMD) $(FLAGS) -o bench.out bench.cpp bigint.o

# unit tests with known values
# random cross-check against Python
test: test_bigint bigint_cli
	./test_bigint.out
	$(PYTHON) check_python.py ./bigint_cli.out

# performance comparison
perf: bench
	$(PYTHON) gen_inputs.py
	./bench.out
	$(PYTHON) bench_python.py

clean:
	rm -f *.o bigint_cli.out test_bigint.out bench.out bench_inputs_*.txt

.PHONY: all test perf clean
