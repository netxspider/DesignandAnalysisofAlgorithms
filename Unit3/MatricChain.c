#include <stdbool.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static bool checked_multiply(long long a, long long b, long long *result) {
    if (a < 0 || b < 0 || (a != 0 && b > LLONG_MAX / a)) {
        return false;
    }
    *result = a * b;
    return true;
}

static bool checked_add(long long a, long long b, long long *result) {
    if (a < 0 || b < 0 || b > LLONG_MAX - a) {
        return false;
    }
    *result = a + b;
    return true;
}

static void print_parenthesization(
    size_t i,
    size_t j,
    size_t cols,
    const size_t *split
) {
    if (i == j) {
        printf("A%zu", i);
        return;
    }

    size_t k = split[i * cols + j];
    printf("(");
    print_parenthesization(i, k, cols, split);
    print_parenthesization(k + 1, j, cols, split);
    printf(")");
}

int main(void) {
    size_t n;
    if (scanf("%zu", &n) != 1 || n == 0 || n == SIZE_MAX) {
        fprintf(stderr, "Enter a positive number of matrices.\n");
        return EXIT_FAILURE;
    }

    size_t rows = n + 1;
    if (rows > SIZE_MAX / rows) {
        fprintf(stderr, "Too many matrices.\n");
        return EXIT_FAILURE;
    }

    size_t cells = rows * rows;
    if (cells > SIZE_MAX / sizeof(long long) ||
        cells > SIZE_MAX / sizeof(size_t) ||
        rows > SIZE_MAX / sizeof(long long)) {
        fprintf(stderr, "Input is too large.\n");
        return EXIT_FAILURE;
    }

    long long *dimensions = malloc(rows * sizeof(*dimensions));
    long long *cost = calloc(cells, sizeof(*cost));
    size_t *split = malloc(cells * sizeof(*split));

    if (dimensions == NULL || cost == NULL || split == NULL) {
        fprintf(stderr, "Failed to allocate memory.\n");
        free(dimensions);
        free(cost);
        free(split);
        return EXIT_FAILURE;
    }

    for (size_t i = 0; i < rows; i++) {
        if (scanf("%lld", &dimensions[i]) != 1 || dimensions[i] <= 0) {
            fprintf(stderr, "Enter positive dimensions for every matrix.\n");
            free(dimensions);
            free(cost);
            free(split);
            return EXIT_FAILURE;
        }
    }

    bool overflow = false;

    for (size_t length = 2; length <= n; length++) {
        for (size_t i = 1; i <= n - length + 1; i++) {
            size_t j = i + length - 1;
            size_t index = i * rows + j;
            cost[index] = LLONG_MAX;

            for (size_t k = i; k < j; k++) {
                long long multiplication_cost;
                long long partial_cost;
                long long total_cost;

                if (!checked_multiply(dimensions[i - 1], dimensions[k],
                                     &multiplication_cost) ||
                    !checked_multiply(multiplication_cost, dimensions[j],
                                     &multiplication_cost) ||
                    !checked_add(cost[i * rows + k],
                                 cost[(k + 1) * rows + j],
                                 &partial_cost) ||
                    !checked_add(partial_cost, multiplication_cost,
                                 &total_cost)) {
                    overflow = true;
                    continue;
                }

                if (total_cost < cost[index]) {
                    cost[index] = total_cost;
                    split[index] = k;
                }
            }

            if (cost[index] == LLONG_MAX) {
                fprintf(stderr, "Minimum cost exceeds the supported range.\n");
                free(dimensions);
                free(cost);
                free(split);
                return EXIT_FAILURE;
            }
        }
    }

    if (overflow) {
        fprintf(stderr, "Some candidate costs exceeded the supported range.\n");
    }

    printf("Minimum multiplication cost: %lld\n", cost[rows + n]);
    printf("Optimal parenthesization: ");
    print_parenthesization(1, n, rows, split);
    printf("\n");

    free(dimensions);
    free(cost);
    free(split);
    return EXIT_SUCCESS;
}