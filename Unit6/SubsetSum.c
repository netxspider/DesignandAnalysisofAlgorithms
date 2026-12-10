#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static bool find_subset(
    const long long *values,
    size_t n,
    size_t index,
    long long remaining,
    bool *selected
) {
    if (remaining == 0) {
        printf("Subset found:");
        bool is_empty = true;

        for (size_t i = 0; i < n; i++) {
            if (selected[i]) {
                printf(" %lld", values[i]);
                is_empty = false;
            }
        }

        if (is_empty) {
            printf(" (empty subset)");
        }
        printf("\n");
        return true;
    }

    if (index == n) {
        return false;
    }

    if (values[index] <= remaining) {
        selected[index] = true;
        if (find_subset(values, n, index + 1,
                        remaining - values[index], selected)) {
            return true;
        }
        selected[index] = false;
    }

    return find_subset(values, n, index + 1, remaining, selected);
}

int main(void) {
    int n_input;
    long long target;

    if (scanf("%d %lld", &n_input, &target) != 2 ||
        n_input < 0 || target < 0) {
        fprintf(stderr, "Enter a non-negative item count and target.\n");
        return EXIT_FAILURE;
    }

    size_t n = (size_t)n_input;
    if (n > SIZE_MAX / sizeof(long long) ||
        n > SIZE_MAX / sizeof(bool)) {
        fprintf(stderr, "Input is too large.\n");
        return EXIT_FAILURE;
    }

    long long *values = n > 0 ? malloc(n * sizeof(*values)) : NULL;
    bool *selected = n > 0 ? calloc(n, sizeof(*selected)) : NULL;

    if (n > 0 && (values == NULL || selected == NULL)) {
        fprintf(stderr, "Failed to allocate memory.\n");
        free(values);
        free(selected);
        return EXIT_FAILURE;
    }

    for (size_t i = 0; i < n; i++) {
        if (scanf("%lld", &values[i]) != 1 || values[i] < 0) {
            fprintf(stderr, "Values must be non-negative integers.\n");
            free(values);
            free(selected);
            return EXIT_FAILURE;
        }
    }

    if (!find_subset(values, n, 0, target, selected)) {
        printf("No subset sums to %lld.\n", target);
    }

    free(values);
    free(selected);
    return EXIT_SUCCESS;
}