#include "search.h"

#include <string.h>

uint64_t rk_hash(const unsigned char *data, size_t length)
{
    uint64_t hash = 0;
    for (size_t i = 0; i < length; i++) {
        hash = (hash * RK_BASE + (uint64_t)data[i]) % RK_MOD;
    }
    return hash;
}

uint64_t rk_roll(uint64_t current, unsigned char outgoing,
                 unsigned char incoming, uint64_t high_power)
{
    uint64_t outgoing_hash =
        ((uint64_t)outgoing * high_power) % RK_MOD;
    uint64_t hash =
        (current >= outgoing_hash) ? current - outgoing_hash
                                   : RK_MOD - (outgoing_hash - current);
    hash = (hash * RK_BASE + (uint64_t)incoming) % RK_MOD;
    return hash;
}

int search_all(const unsigned char *text, size_t n,
               const unsigned char *pattern, size_t m,
               match_fn emit, void *context)
{
    if (m == 0 || pattern == NULL || emit == NULL ||
        (n > 0 && text == NULL)) {
        return SEARCH_BAD_ARGUMENT;
    }
    if (m > n) {
        return SEARCH_OK;
    }

    uint64_t pattern_hash = rk_hash(pattern, m);
    uint64_t text_hash = rk_hash(text, m);
    uint64_t high_power = 1;
    for (size_t i = 1; i < m; i++) {
        high_power = (high_power * RK_BASE) % RK_MOD;
    }

    for (size_t start = 0; start <= n - m; start++) {
        if (text_hash == pattern_hash &&
            memcmp(text + start, pattern, m) == 0) {
            if (emit(start, context) != 0) {
                return SEARCH_OUTPUT_ERROR;
            }
        }
        if (start < n - m) {
            text_hash = rk_roll(text_hash, text[start],
                                text[start + m], high_power);
        }
    }
    return SEARCH_OK;
}
