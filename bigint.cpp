// bigint.cpp
//
// fixed-capacity non-negative big integer.
// representation: array of 64 32-bit "limbs", least significant first.

#include "bigint.hpp"
#include <cstdint>
#include <string>

// Returns 0-15 for a hex digit, or -1 if c is not a hex digit.
static int hex_value(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

// Number of limbs including the highest nonzero one (0 for zero).
static int used_limbs(const Bigint& bint) {
    int n = BIGINT_NUM_LIMBS;
    while (n > 0 && bint.limbs[n - 1] == 0) --n;
    return n;
}

const char* bigint_status_name(BigintStatus status) {
    switch (status) {
        case BigintStatus::Ok:               return "Ok";
        case BigintStatus::EmptyInput:       return "Empty Input";
        case BigintStatus::InvalidCharacter: return "Invalid Character";
        case BigintStatus::TooLarge:         return "Too Large";
        case BigintStatus::Overflow:         return "Overflow";
    }
    return "Unknown";
}

BigintStatus bigint_init(Bigint& out, const std::string& hex) {
    if (hex.empty()) return BigintStatus::EmptyInput;

    // Check for invalid hex digits
    for (std::size_t i = 0; i < hex.size(); ++i) {
        if (hex_value(hex[i]) < 0) return BigintStatus::InvalidCharacter;
    }

    // Skip leading zeros, then count hex digits
    std::size_t first = 0;
    while (first < hex.size() && hex[first] == '0') ++first;
    const std::size_t length = hex.size() - first;
    if (length > static_cast<std::size_t>(BIGINT_MAX_HEX_DIGITS)) {
        return BigintStatus::TooLarge;
    }

    // 1 hex digit  = 4 bits
    // 1 limb       = 8 digits
    // pos(digit k) = 4 * (k % 8)
    Bigint result;
    for (std::size_t k = 0; k < length; ++k) {
        const std::uint32_t digit = static_cast<std::uint32_t>(hex_value(hex[hex.size() - 1 - k]));
        int limb_index = k / 8;
        int slot       = k % 8;
        int bit_shift  = 4 * slot;
        std::uint32_t shifted = digit << bit_shift;                     // shift digit to correct position
        result.limbs[limb_index] = result.limbs[limb_index] | shifted;  // XOR into limb
    }
    out = result;
    return BigintStatus::Ok;
}

std::string bigint_to_string(const Bigint& bint) {
    const int n = used_limbs(bint);
    if (n == 0) return "0";

    std::string s;
    char buf[9];

    // Remove leading zeroes from first limb
    std::snprintf(buf, sizeof buf, "%x", static_cast<unsigned>(bint.limbs[n - 1]));
    s += buf;

    // Append remaining limbs (8 hex digits each)
    for (int i = n - 2; i >= 0; --i) {
        std::snprintf(buf, sizeof buf, "%08x", static_cast<unsigned>(bint.limbs[i]));
        s += buf;
    }
    return s;
}

BigintStatus bigint_multiply(const Bigint& a, const Bigint& b, Bigint& out) {
    const int la = used_limbs(a);
    const int lb = used_limbs(b);
    const int maxl = la + lb;

    // Allocate space twice as wide as Bigint to detect overflow
    std::uint32_t t[2 * BIGINT_NUM_LIMBS];
    // Initialize to zero
    for (int i = 0; i < 2 * BIGINT_NUM_LIMBS; ++i) t[i] = 0;

    // Multiply a[i] by every b[j] and add the result into position i+j
    for (int i = 0; i < la; ++i) {
        std::uint64_t carry = 0;
        for (int j = 0; j < lb; ++j) {
            const std::uint64_t product = static_cast<std::uint64_t>(a.limbs[i]) * b.limbs[j] + t[i + j] + carry;
            t[i + j] = static_cast<std::uint32_t>(product);  // low 32 bits
            carry = product >> 32;                           // high 32 bits
        }
        t[i + lb] = static_cast<std::uint32_t>(carry);
    }

    // Check for overflow
    for (int k = BIGINT_NUM_LIMBS; k < maxl; ++k) {
        if (t[k] != 0) return BigintStatus::Overflow;
    }

    // Copy the result to out
    for (int k = 0; k < BIGINT_NUM_LIMBS; ++k) {
        out.limbs[k] = (k < maxl) ? t[k] : 0;
    }
    return BigintStatus::Ok;
}

bool bigint_equal(const Bigint& a, const Bigint& b) {
    for (int k = 0; k < BIGINT_NUM_LIMBS; ++k) {
        if (a.limbs[k] != b.limbs[k]) return false;
    }
    return true;
}
