#!/usr/bin/env python3
"""
Time Python's built-in int multiplication on the same operands as bench.cpp.
The cost of an equivalent empty loop is measured separately and subtracted.

Usage: python3 bench_python.py
"""
from time import perf_counter

REPS = 5000

def load(bits):
    with open(f"bench_inputs_{bits}.txt") as f:
        return [(int(a, 16), int(b, 16)) for a, b in (line.split() for line in f)]

def time_mult(pairs, reps):
    t0 = perf_counter()
    for _ in range(reps):
        for a, b in pairs:
            a * b
    return perf_counter() - t0

def time_empty(pairs, reps):
    t0 = perf_counter()
    for _ in range(reps):
        for a, b in pairs:
            pass
    return perf_counter() - t0

def main():
    print(f"Python int multiply, {REPS} passes")
    print("bits\tmults\tns/mult")
    for bits in (256, 512, 1024):
        pairs = load(bits)
        time_mult(pairs, 5)  # untimed warm-up
        t_mult = time_mult(pairs, REPS)
        t_empty = time_empty(pairs, REPS)
        mults = REPS * len(pairs)
        elapsed_mult  = t_mult - t_empty
        secs_per_mult = elapsed_mult / mults
        ns_per_mult   = secs_per_mult * 1000000000
        ns_text       = f"{ns_per_mult:.2f}"

        print(f"{bits}\t{mults}\t{ns_text}")

if __name__ == "__main__":
    main()
