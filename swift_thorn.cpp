#include "swift_thorn.h"

void count_zeros() {
    int n = 102030;
    int zeros = 0;
    while (n > 0) { if (n % 10 == 0) zeros += 1; n /= 10; }
    (void)zeros;
}

void validate_utf8_sequence() {
    std::vector<unsigned int> bytes = {0x48u, 0xC3u, 0xA9u, 0xE2u, 0x82u, 0xACu, 0xFFu};
    bool valid = true;
    std::size_t i = 0;
    while (i < bytes.size() && valid) {
        unsigned int lead = bytes[i];
        std::size_t extra = lead < 0x80u ? 0 : (lead >> 5) == 0x6u ? 1 : (lead >> 4) == 0xEu ? 2 : (lead >> 3) == 0x1Eu ? 3 : 9;
        if (extra == 9 || i + extra >= bytes.size()) { valid = false; break; }
        for (std::size_t k = 1; k <= extra; ++k) {
            if ((bytes[i + k] & 0xC0u) != 0x80u) valid = false;
        }
        i += extra + 1;
    }
    int result = valid ? 1 : 0;
    (void)result;
}

void measure_prime_gap() {
    int start = 1000;
    auto prime = [](int x) {
        if (x < 2) return false;
        for (int d = 2; d * d <= x; ++d) if (x % d == 0) return false;
        return true;
    };
    int first = start;
    while (!prime(first)) ++first;
    int second = first + 1;
    while (!prime(second)) ++second;
    int gap = second - first;
    (void)gap;
}

void compute_cross_product_3d() {
    long long a[3] = {2, 3, 4};
    long long b[3] = {5, 6, 7};
    long long cx = a[1] * b[2] - a[2] * b[1];
    long long cy = a[2] * b[0] - a[0] * b[2];
    long long cz = a[0] * b[1] - a[1] * b[0];
    long long perpendicular_check = cx * a[0] + cy * a[1] + cz * a[2];
    long long magnitude_sq = cx * cx + cy * cy + cz * cz;
    long long result = magnitude_sq + perpendicular_check;
    (void)result;
}
