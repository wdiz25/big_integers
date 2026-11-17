#!/usr/bin/env python3
"""
Generate benchmark operands used by bench.cpp and bench_python.py.
Writes bench_inputs_<bits>.txt for bits in 256, 512, 1024.
Each file has NUM_PAIRS lines "a_hex b_hex" with <bits> bits each.
"""
import random

NUM_PAIRS = 1000
SIZES = (256, 512, 1024)

def main():
    for bits in SIZES:
        rng = random.Random(12345 + bits)
        with open(f"bench_inputs_{bits}.txt", "w") as f:
            for _ in range(NUM_PAIRS):
                a = rng.getrandbits(bits) | (1 << (bits - 1))
                b = rng.getrandbits(bits) | (1 << (bits - 1))
                f.write(f"{a:x} {b:x}\n")
    print(f"Wrote inputs for {SIZES} bits, {NUM_PAIRS} pairs each.")

if __name__ == "__main__":
    main()
