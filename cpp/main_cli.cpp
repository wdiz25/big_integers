// main_cli.cpp
//
// reads whitespace-separated pairs of hex numbers and prints the product in hex, or "ERROR: <status>"

#include "bigint.hpp"
#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false); // optimize for speed
    std::string sa, sb;
    while (std::cin >> sa >> sb) {
        Bigint a, b, product;
        BigintStatus st = bigint_init(a, sa);
        if (st == BigintStatus::Ok) st = bigint_init(b, sb);
        if (st == BigintStatus::Ok) st = bigint_multiply(a, b, product);

        if (st == BigintStatus::Ok) {
            std::cout << bigint_to_string(product) << '\n';
        } else {
            std::cout << "ERROR: " << bigint_status_name(st) << '\n';
        }
    }
    return 0;
}
