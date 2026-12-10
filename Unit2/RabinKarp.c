#include <stdio.h>
#include <string.h>

#define D 256

void rabin_karp(const char *pattern, const char *text, int q) {
    size_t m = strlen(pattern);
    size_t n = strlen(text);

    if (q <= 0) {
        fprintf(stderr, "The modulus must be positive.\n");
        return;
    }

    if (m == 0) {
        for (size_t i = 0; i <= n; i++) {
            printf("Pattern found at index %zu\n", i);
        }
        return;
    }

    if (m > n) {
        return;
    }

    long long h = 1;
    long long pattern_hash = 0;
    long long text_hash = 0;

    for (size_t i = 0; i < m - 1; i++) {
        h = (h * D) % q;
    }

    for (size_t i = 0; i < m; i++) {
        pattern_hash = (D * pattern_hash +
                        (unsigned char)pattern[i]) % q;
        text_hash = (D * text_hash +
                     (unsigned char)text[i]) % q;
    }

    for (size_t i = 0; i <= n - m; i++) {
        if (pattern_hash == text_hash) {
            size_t j = 0;
            while (j < m && text[i + j] == pattern[j]) {
                j++;
            }
            if (j == m) {
                printf("Pattern found at index %zu\n", i);
            }
        }

        if (i < n - m) {
            text_hash = (D * (text_hash -
                         (unsigned char)text[i] * h) +
                         (unsigned char)text[i + m]) % q;

            if (text_hash < 0) {
                text_hash += q;
            }
        }
    }
}

int main(void) {
    const char *text = "AABAACAADAABAABA";
    const char *pattern = "AABA";

    rabin_karp(pattern, text, 101);
    return 0;
}