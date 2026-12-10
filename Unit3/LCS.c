#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static bool longest_common_subsequence(
    const char *a,
    const char *b,
    char **result,
    size_t *length
) {
    if (a == NULL || b == NULL || result == NULL || length == NULL) {
        return false;
    }

    *result = NULL;
    *length = 0;

    size_t m = strlen(a);
    size_t n = strlen(b);

    if (m == SIZE_MAX || n == SIZE_MAX) {
        return false;
    }

    size_t rows = m + 1;
    size_t cols = n + 1;

    if (rows > SIZE_MAX / cols) {
        return false;
    }

    size_t cells = rows * cols;
    if (cells > SIZE_MAX / sizeof(size_t)) {
        return false;
    }

    size_t *dp = calloc(cells, sizeof(*dp));
    if (dp == NULL) {
        return false;
    }

    for (size_t i = 1; i <= m; i++) {
        for (size_t j = 1; j <= n; j++) {
            size_t current = i * cols + j;

            if (a[i - 1] == b[j - 1]) {
                dp[current] = dp[(i - 1) * cols + (j - 1)] + 1;
            } else {
                size_t above = dp[(i - 1) * cols + j];
                size_t left = dp[i * cols + (j - 1)];
                dp[current] = above > left ? above : left;
            }
        }
    }

    size_t lcs_length = dp[m * cols + n];
    if (lcs_length == SIZE_MAX) {
        free(dp);
        return false;
    }

    char *sequence = malloc(lcs_length + 1);
    if (sequence == NULL) {
        free(dp);
        return false;
    }

    sequence[lcs_length] = '\0';

    size_t i = m;
    size_t j = n;
    size_t k = lcs_length;

    while (i > 0 && j > 0) {
        if (a[i - 1] == b[j - 1]) {
            sequence[--k] = a[i - 1];
            i--;
            j--;
        } else if (dp[(i - 1) * cols + j] >= dp[i * cols + (j - 1)]) {
            i--;
        } else {
            j--;
        }
    }

    free(dp);
    *result = sequence;
    *length = lcs_length;
    return true;
}

int main(void) {
    const char *first = "AGGTAB";
    const char *second = "GXTXAYB";
    char *sequence;
    size_t length;

    if (!longest_common_subsequence(first, second, &sequence, &length)) {
        fprintf(stderr, "Failed to compute the LCS.\n");
        return EXIT_FAILURE;
    }

    printf("LCS: %s\nLength: %zu\n", sequence, length);

    free(sequence);
    return EXIT_SUCCESS;
}