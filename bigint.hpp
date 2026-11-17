// bigint.hpp
//
// fixed-capacity non-negative big integer.
// representation: array of 64 32-bit "limbs", least significant first.

#ifndef BIGINT_HPP
#define BIGINT_HPP

#include <cstdint>
#include <string>

const int BIGINT_MAX_BITS       = 2048;
const int BIGINT_NUM_LIMBS      = 64;    // 2048 / 32
const int BIGINT_MAX_HEX_DIGITS = 512;   // 2048 / 4

struct Bigint {
    std::uint32_t limbs[BIGINT_NUM_LIMBS] = {};  // starts as zero
};

enum class BigintStatus {
    Ok,
    EmptyInput,        // bigint_init: empty string
    InvalidCharacter,  // bigint_init: non-hex character
    TooLarge,          // bigint_init: value needs more than 2048 bits
    Overflow           // bigint_multiply: product needs more than 2048 bits
};

const char* bigint_status_name(BigintStatus status);

// Parses a hex string (upper/lower case, leading zeros allowed, no "0x").
// On any error, `out` is left unchanged and an error status is returned.
BigintStatus bigint_init(Bigint& out, const std::string& hex);

// Lowercase hex, most significant digit first, no leading zeros ("0" for zero).
std::string bigint_to_string(const Bigint& x);

// out = a * b. On overflow (> 2048 bits), `out` is left unchanged and
// BigintStatus::Overflow is returned.
BigintStatus bigint_multiply(const Bigint& a, const Bigint& b, Bigint& out);

bool bigint_equal(const Bigint& a, const Bigint& b);

#endif
