// test_bigint.cpp
//
// unit tests with known values

#include <iostream>
#include <string>
#include "bigint.hpp"

static int failures = 0;
static int checks = 0;

static void check(bool condition, int line) {
    ++checks;
    if (!condition) {
        ++failures;
        std::cerr << "FAIL line " << line << '\n';
    }
}

// parses hex and returns the value.
static Bigint make(const std::string& hex) {
    Bigint x;
    BigintStatus st = bigint_init(x, hex);
    check(st == BigintStatus::Ok, __LINE__);
    return x;
}

// returns the product's hex string, or "ERROR: <status>".
static std::string mul(const std::string& a, const std::string& b) {
    Bigint x = make(a), y = make(b), p;
    BigintStatus st = bigint_multiply(x, y, p);
    if (st != BigintStatus::Ok) return std::string("ERROR: ") + bigint_status_name(st);
    return bigint_to_string(p);
}

static void test_init_and_to_string() {
    check(bigint_to_string(make("0"))      == "0",  __LINE__);
    check(bigint_to_string(make("0000"))   == "0",  __LINE__);
    check(bigint_to_string(make("1"))      == "1",  __LINE__);
    check(bigint_to_string(make("00ff"))   == "ff", __LINE__);
    check(bigint_to_string(make("ABCDEF")) == "abcdef", __LINE__);
    check(bigint_to_string(make("aBcDeF")) == "abcdef", __LINE__);
    check(bigint_to_string(make("ab54a98ceb1f0ad2")) == "ab54a98ceb1f0ad2", __LINE__);
    check(bigint_to_string(make("100000000")) == "100000000", __LINE__);
    check(bigint_to_string(make("ffffffff"))  == "ffffffff",  __LINE__);
    check(bigint_to_string(make("1000000000000000000000000")) == "1000000000000000000000000", __LINE__);

    // 512 hex digits (2048 bits) is the largest accepted size
    const std::string max_val(BIGINT_MAX_HEX_DIGITS, 'f');
    check(bigint_to_string(make(max_val)) == max_val, __LINE__);
    // leading zeros beyond 512 digits are fine
    check(bigint_to_string(make("000" + max_val)) == max_val, __LINE__);

    // round-trip test: init -> to_string -> init -> to_string
    check(bigint_to_string(make("100000000000000001")) == "100000000000000001", __LINE__);
}

static void test_init_errors() {
    Bigint x = make("abc");

    check(bigint_init(x, "")      == BigintStatus::EmptyInput,       __LINE__);
    check(bigint_init(x, "xyz")   == BigintStatus::InvalidCharacter, __LINE__);
    check(bigint_init(x, "0x1f")  == BigintStatus::InvalidCharacter, __LINE__);
    check(bigint_init(x, "12 34") == BigintStatus::InvalidCharacter, __LINE__);
    check(bigint_init(x, "-1")    == BigintStatus::InvalidCharacter, __LINE__);
    check(bigint_init(x, "00g0")  == BigintStatus::InvalidCharacter, __LINE__);
    check(bigint_init(x, "1" + std::string(512, '0')) == BigintStatus::TooLarge, __LINE__);  // 2049 bits

    // x must be untouched by all the failed calls
    check(bigint_to_string(x) == "abc", __LINE__);
}

static void test_multiply_basic() {
    check(mul("0", "0")      == "0",      __LINE__);
    check(mul("0", "abcdef") == "0",      __LINE__);
    check(mul("abcdef", "0") == "0",      __LINE__);
    check(mul("1", "abcdef") == "abcdef", __LINE__);
    check(mul("abcdef", "1") == "abcdef", __LINE__);
    check(mul("7b", "38")    == "1ae8",   __LINE__);
    check(mul("ffffffff", "ffffffff") == "fffffffe00000001", __LINE__);
    check(mul("ab54a98ceb1f0ad2", "ab54a98ceb1f0ad2") == "72aa3681f6e120d4a3ff1b512b511444", __LINE__);
    check(mul("deadbeefcafebabe1234567890abcdef", "fedcba9876543210ffffffff00000001")
          == "ddb06310dc4c1aa09369161504859af14950e3a89ed7bf248188888990abcdef", __LINE__);
    check(mul("DEADBEEF", "1") == "deadbeef", __LINE__);
}

static void test_multiply_commutative() {
    const std::string a = "deadbeefcafebabe1234567890abcdef0011223344556677";
    const std::string b = "fedcba9876543210ffffffff00000001abcdef";
    check(mul(a, b) == mul(b, a), __LINE__);
}

static void test_multiply_boundaries() {
    // (2^1024 - 1)^2 = 2^2048 - 2^1025 + 1 : exactly 2048 bits
    const std::string f1024(256, 'f');
    const std::string expected = std::string(255, 'f') + "e" + std::string(255, '0') + "1";
    check(expected.size() == 512,        __LINE__);
    check(mul(f1024, f1024) == expected, __LINE__);

    // 2^1024 * 2^1024 = 2^2048 : one bit too many
    const std::string two_1024 = "1" + std::string(256, '0');
    check(mul(two_1024, two_1024) == "ERROR: Overflow", __LINE__);

    // 2^1023 * 2^1024 = 2^2047 : fits
    const std::string two_1023 = "8" + std::string(255, '0');
    check(mul(two_1023, two_1024) == "8" + std::string(511, '0'), __LINE__);

    // (2^2048 - 1) * 1 fits, * 2 doesn't
    const std::string max_val(512, 'f');
    check(mul(max_val, "1") == max_val,           __LINE__);
    check(mul(max_val, "2") == "ERROR: Overflow", __LINE__);
    check(mul(max_val, "0") == "0",               __LINE__);
}

static void test_multiply_aliasing() {
    Bigint a = make("ffffffff");
    check(bigint_multiply(a, a, a) == BigintStatus::Ok, __LINE__);
    check(bigint_to_string(a) == "fffffffe00000001",    __LINE__);

    // out is unchanged on overflow
    Bigint big = make(std::string(512, 'f'));
    Bigint two = make("2");
    Bigint out = make("1234");
    check(bigint_multiply(big, two, out) == BigintStatus::Overflow, __LINE__);
    check(bigint_to_string(out) == "1234",                          __LINE__);
}

int main() {
    test_init_and_to_string();
    test_init_errors();
    test_multiply_basic();
    test_multiply_commutative();
    test_multiply_boundaries();
    test_multiply_aliasing();

    if (failures == 0) {
        std::cout << "All " << checks << " checks passed.\n";
        return 0;
    }
    std::cout << failures << " of " << checks << " checks FAILED.\n";
    return 1;
}
