CMD    = g++
FLAGS  = -std=c++17 -O2 -Wall -Wextra -Wshadow
PYTHON = uv run

all: bigint_cli.out test_bigint.out bench.out

bigint.o: cpp/bigint.cpp cpp/bigint.hpp
	$(CMD) $(FLAGS) -c cpp/bigint.cpp

bigint_cli.out: cpp/main_cli.cpp bigint.o cpp/bigint.hpp
	$(CMD) $(FLAGS) -o bigint_cli.out cpp/main_cli.cpp bigint.o

test_bigint.out: cpp/test_bigint.cpp bigint.o cpp/bigint.hpp
	$(CMD) $(FLAGS) -o test_bigint.out cpp/test_bigint.cpp bigint.o

bench.out: cpp/bench.cpp bigint.o cpp/bigint.hpp
	$(CMD) $(FLAGS) -o bench.out cpp/bench.cpp bigint.o

# unit tests with known values
# random cross-check against Python
test: test_bigint.out bigint_cli.out
	./test_bigint.out
	$(PYTHON) python/check_python.py ./bigint_cli.out

# performance comparison
perf: bench.out
	$(PYTHON) python/gen_inputs.py
	./bench.out
	$(PYTHON) python/bench_python.py

clean:
	rm -f *.o bigint_cli.out test_bigint.out bench.out bench_inputs_*.txt

.PHONY: all test perf clean
