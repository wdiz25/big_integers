#!/usr/bin/env python3
"""
Cross-check the C++ bigint multiplication against Python

Usage: python3 check_python.py ./bigint_cli [num_random_cases] [seed]
"""
import random
import subprocess
import sys

MAX_BITS = 2048

def expected_product(a_hex, b_hex):
    p = int(a_hex, 16) * int(b_hex, 16)
    if p.bit_length() > MAX_BITS:
        return "ERROR: Overflow"
    return format(p, "x")


def decorate(x, rng):
    """Format x as hex with random case and random leading zeros."""
    s = format(x, "x")
    if rng.random() < 0.5:
        s = s.upper()
    if rng.random() < 0.3:
        s = "0" * rng.randint(1, 20) + s
    return s


def edge_values():
    vals = [0, 1, 2, 0xFFFFFFFF, 1 << 32, (1 << 32) + 1, (1 << 64) - 1]
    for k in (31, 32, 33, 63, 64, 65, 255, 256, 511, 512, 1023, 1024, 1025, 2047):
        vals += [1 << k, (1 << k) - 1]
    vals.append((1 << MAX_BITS) - 1)
    return sorted(set(v for v in vals if v.bit_length() <= MAX_BITS))


def build_cases(n_random, rng):
    cases = []
    edges = edge_values()
    # all pairs of edge values
    for a in edges:
        for b in edges:
            cases.append((format(a, "x"), format(b, "x")))
    # random operands with independent bit lengths, some will overflow
    for _ in range(n_random):
        la = rng.randint(1, MAX_BITS)
        lb = rng.randint(1, MAX_BITS)
        if rng.random() < 0.6:
            lb = rng.randint(1, max(1, MAX_BITS - la))  # bias toward fitting
        a = rng.getrandbits(la)
        b = rng.getrandbits(lb)
        cases.append((decorate(a, rng), decorate(b, rng)))
    # operands of the benchmark sizes
    for bits in (256, 512, 1024):
        for _ in range(200):
            a = rng.getrandbits(bits) | (1 << (bits - 1))
            b = rng.getrandbits(bits) | (1 << (bits - 1))
            cases.append((format(a, "x"), format(b, "x")))
    # invalid inputs
    bad = [
        ("zz", "1", "ERROR: Invalid Character"),
        ("1", "0x10", "ERROR: Invalid Character"),
        ("1" + "0" * 512, "1", "ERROR: Too Large"),
    ]
    return cases, bad


def main():
    if len(sys.argv) < 2:
        print(__doc__)
        return 2
    cli = sys.argv[1]
    n_random = int(sys.argv[2]) if len(sys.argv) > 2 else 5000
    seed = int(sys.argv[3]) if len(sys.argv) > 3 else 20261115
    rng = random.Random(seed)

    cases, bad = build_cases(n_random, rng)
    inputs = [f"{a} {b}" for a, b in cases] + [f"{a} {b}" for a, b, _ in bad]
    expected = [expected_product(a, b) for a, b in cases] + [e for _, _, e in bad]

    proc = subprocess.run(
        [cli], input="\n".join(inputs) + "\n", capture_output=True, text=True, check=True
    )
    actual = proc.stdout.split("\n")[:-1]

    if len(actual) != len(expected):
        print(f"FAIL: expected {len(expected)} output lines, got {len(actual)}")
        return 1

    mismatches = 0
    for line_no, (inp, exp, act) in enumerate(zip(inputs, expected, actual), 1):
        if exp != act:
            mismatches += 1
            if mismatches <= 5:
                print(f"MISMATCH on case {line_no}:\n  input:    {inp[:120]}\n"
                      f"  expected: {exp[:120]}\n  actual:   {act[:120]}")

    overflow = sum(1 for e in expected if e == "ERROR: Overflow")
    print(f"seed={seed}: {len(expected)} cases ({overflow} expected overflows), "
          f"{mismatches} mismatches")
    return 1 if mismatches else 0


if __name__ == "__main__":
    sys.exit(main())
