#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int item_count_input;
    int capacity_input;

    if (scanf("%d %d", &item_count_input, &capacity_input) != 2 ||
        item_count_input < 0 || capacity_input < 0) {
        fprintf(stderr, "Enter a non-negative item count and capacity.\n");
        return EXIT_FAILURE;
    }

    size_t n = (size_t)item_count_input;
    size_t capacity = (size_t)capacity_input;
    size_t rows = n + 1;
    size_t cols = capacity + 1;

    if (rows > SIZE_MAX / cols) {
        fprintf(stderr, "Input is too large.\n");
        return EXIT_FAILURE;
    }

    size_t cells = rows * cols;
    if (cells > SIZE_MAX / sizeof(long long) ||
        n > SIZE_MAX / sizeof(int) ||
        n > SIZE_MAX / sizeof(long long)) {
        fprintf(stderr, "Input is too large.\n");
        return EXIT_FAILURE;
    }

    int *weights = n > 0 ? malloc(n * sizeof(*weights)) : NULL;
    long long *values = n > 0 ? malloc(n * sizeof(*values)) : NULL;
    long long *dp = calloc(cells, sizeof(*dp));

    if ((n > 0 && (weights == NULL || values == NULL)) || dp == NULL) {
        fprintf(stderr, "Failed to allocate memory.\n");
        free(weights);
        free(values);
        free(dp);
        return EXIT_FAILURE;
    }

    for (size_t i = 0; i < n; i++) {
        if (scanf("%d %lld", &weights[i], &values[i]) != 2 ||
            weights[i] < 0 || values[i] < 0) {
            fprintf(stderr, "Each item's weight and value must be non-negative.\n");
            free(weights);
            free(values);
            free(dp);
            return EXIT_FAILURE;
        }
    }

    for (size_t i = 1; i <= n; i++) {
        for (size_t c = 0; c <= capacity; c++) {
            long long best = dp[(i - 1) * cols + c];
            size_t weight = (size_t)weights[i - 1];

            if (weight <= c) {
                long long previous = dp[(i - 1) * cols + (c - weight)];
                if (values[i - 1] > LLONG_MAX - previous) {
                    fprintf(stderr, "A computed value exceeds the supported range.\n");
                    free(weights);
                    free(values);
                    free(dp);
                    return EXIT_FAILURE;
                }

                long long include = previous + values[i - 1];
                if (include > best) {
                    best = include;
                }
            }

            dp[i * cols + c] = best;
        }
    }

    printf("Maximum value: %lld\n", dp[n * cols + capacity]);
    printf("Selected item indices (1-based):");

    size_t remaining_capacity = capacity;
    for (size_t i = n; i > 0; i--) {
        if (dp[i * cols + remaining_capacity] !=
            dp[(i - 1) * cols + remaining_capacity]) {
            printf(" %zu", i);
            remaining_capacity -= (size_t)weights[i - 1];
        }
    }
    printf("\n");

    free(weights);
    free(values);
    free(dp);
    return EXIT_SUCCESS;
}