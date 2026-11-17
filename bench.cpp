// bench.cpp
//
// time bigint_multiply on the operands in bench_inputs_<bits>.txt.
// only the actual multiplications are timed.
//
// Usage: ./bench

#include <chrono>
#include <vector>
#include <fstream>
#include <iostream>
#include <cstdint>
#include <cstdlib>
#include <string>
#include <utility>
#include "bigint.hpp"

using Clock = std::chrono::steady_clock;
const int REPS = 5000;

// read pairs of Bigints from bench_inputs_<bits>.txt
static std::vector<std::pair<Bigint, Bigint>> load(int bits) {
    const std::string path = "bench_inputs_" + std::to_string(bits) + ".txt";
    std::ifstream in(path);
    if (!in) {
        std::cerr << "Cannot open " << path << " (run gen_inputs.py first)\n";
        std::exit(1);
    }
    std::vector<std::pair<Bigint, Bigint>> pairs;
    std::string sa, sb;
    while (in >> sa >> sb) {
        Bigint a, b;
        if (bigint_init(a, sa) != BigintStatus::Ok || bigint_init(b, sb) != BigintStatus::Ok) {
            std::cerr << "Bad input in " << path << '\n';
            std::exit(1);
        }
        pairs.emplace_back(a, b);
    }
    return pairs;
}

// one multiplication pass over all pairs
static void run_pass(const std::vector<std::pair<Bigint, Bigint>>& pairs) {
    for (const auto& p : pairs) {
        Bigint out;
        if (bigint_multiply(p.first, p.second, out) != BigintStatus::Ok) {
            std::cerr << "Unexpected overflow in benchmark\n";
            std::exit(1);
        }
    }
}

int main() {
    std::cout << "C++ bigint_multiply, " << REPS << " passes\n";
    std::cout << "bits\tmults\tns/mult\n";

    for (int bits : {256, 512, 1024}) {
        const auto pairs = load(bits);
        run_pass(pairs);  // untimed warm-up

        const auto start = Clock::now();
        for (int r = 0; r < REPS; ++r) run_pass(pairs);
        const auto stop = Clock::now();

        const double ns = std::chrono::duration<double, std::nano>(stop - start).count();
        const double mults = static_cast<double>(REPS) * pairs.size();
        std::cout << bits << "\t" << static_cast<long long>(mults) << "\t" << ns / mults << "\n";
    }
    return 0;
}
