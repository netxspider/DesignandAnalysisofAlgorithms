#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void compute_lps(const char *pattern, size_t m, size_t *lps) {
    size_t length = 0;
    lps[0] = 0;

    for (size_t i = 1; i < m; ) {
        if (pattern[i] == pattern[length]) {
            lps[i++] = ++length;
        } else if (length > 0) {
            length = lps[length - 1];
        } else {
            lps[i++] = 0;
        }
    }
}

static void kmp_search(const char *text, const char *pattern) {
    size_t n = strlen(text);
    size_t m = strlen(pattern);

    if (m == 0) {
        for (size_t i = 0; i <= n; i++) {
            printf("Pattern found at index %zu\n", i);
        }
        return;
    }

    size_t *lps = malloc(m * sizeof(*lps));
    if (lps == NULL) {
        fprintf(stderr, "Failed to allocate memory for the LPS table.\n");
        return;
    }

    compute_lps(pattern, m, lps);

    size_t i = 0;
    size_t j = 0;

    while (i < n) {
        if (text[i] == pattern[j]) {
            i++;
            j++;
        }

        if (j == m) {
            printf("Pattern found at index %zu\n", i - j);
            j = lps[j - 1];
        } else if (i < n && text[i] != pattern[j]) {
            if (j > 0) {
                j = lps[j - 1];
            } else {
                i++;
            }
        }
    }

    free(lps);
}

int main(void) {
    const char *text = "ABABABAB";
    const char *pattern = "ABAB";

    kmp_search(text, pattern);
    return 0;
}