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

void longest_palindrome_center_expand() {
    std::string s = "forgeeksskeegfor";
    int best_len = 0, best_start = 0;
    for (int center = 0; center < static_cast<int>(s.size()); ++center) {
        for (int odd = 0; odd <= 1; ++odd) {
            int l = center, r = center + odd;
            while (l >= 0 && r < static_cast<int>(s.size()) && s[static_cast<std::size_t>(l)] == s[static_cast<std::size_t>(r)]) {
                if (r - l + 1 > best_len) { best_len = r - l + 1; best_start = l; }
                --l;
                ++r;
            }
        }
    }
    std::string palindrome = s.substr(static_cast<std::size_t>(best_start), static_cast<std::size_t>(best_len));
    (void)palindrome;
}

void check_skew_symmetric_matrix() {
    std::vector<std::vector<int>> m = {{0, 2, -3}, {-2, 0, 4}, {3, -4, 0}};
    bool skew = true;
    for (std::size_t i = 0; i < m.size() && skew; ++i)
        for (std::size_t j = 0; j < m.size(); ++j)
            if (m[i][j] != -m[j][i]) { skew = false; break; }
    int result = skew ? 1 : 0;
    (void)result;
}

void first_missing_positive() {
    std::vector<int> nums = {3, 4, -1, 1, 7, 2, 2};
    const std::size_t n = nums.size();
    for (std::size_t i = 0; i < n; ++i) {
        int guard = 0;
        while (nums[i] > 0 && nums[i] <= static_cast<int>(n) &&
               nums[static_cast<std::size_t>(nums[i] - 1)] != nums[i] && guard < 50) {
            std::swap(nums[i], nums[static_cast<std::size_t>(nums[i] - 1)]);
            ++guard;
        }
    }
    int missing = static_cast<int>(n) + 1;
    for (std::size_t i = 0; i < n; ++i)
        if (nums[i] != static_cast<int>(i) + 1) { missing = static_cast<int>(i) + 1; break; }
    (void)missing;
}

void count_utf16_code_units() {
    unsigned int codepoints[4] = {0x41u, 0x7FFu, 0x10000u, 0x1F4A9u};
    int units = 0;
    int surrogate_pairs = 0;
    for (unsigned int cp : codepoints) {
        if (cp >= 0x10000u) {
            units += 2;
            ++surrogate_pairs;
        } else {
            units += 1;
        }
    }
    int result = units * 10 + surrogate_pairs;
    (void)result;
}

void compute_max_product_subarray() {
    std::vector<long long> nums = {2, 3, -2, 4, -1, 5};
    long long max_here = nums[0], min_here = nums[0], best = nums[0];
    for (std::size_t i = 1; i < nums.size(); ++i) {
        long long x = nums[i];
        long long a = x, b = max_here * x, c = min_here * x;
        long long hi = a > b ? a : b; hi = hi > c ? hi : c;
        long long lo = a < b ? a : b; lo = lo < c ? lo : c;
        max_here = hi;
        min_here = lo;
        if (max_here > best) best = max_here;
    }
    (void)best;
}

void detect_duck_number() {
    std::string text = "07023";
    bool leading_zero = !text.empty() && text[0] == '0';
    bool has_zero_inside = false;
    for (std::size_t i = 1; i < text.size(); ++i) {
        if (text[i] == '0') has_zero_inside = true;
    }
    bool duck = has_zero_inside && !leading_zero;
    (void)duck;
}
