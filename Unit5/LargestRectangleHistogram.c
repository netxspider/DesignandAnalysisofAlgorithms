#include <limits.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

static bool largest_rectangle(
    const long long *heights,
    size_t count,
    long long *max_area
) {
    if (count == SIZE_MAX || count + 1 > SIZE_MAX / sizeof(size_t)) {
        fprintf(stderr, "Histogram is too large.\n");
        return false;
    }

    size_t *stack = malloc((count + 1) * sizeof(*stack));
    if (stack == NULL) {
        fprintf(stderr, "Failed to allocate memory for the stack.\n");
        return false;
    }

    size_t top = 0;
    *max_area = 0;

    for (size_t i = 0; i <= count; i++) {
        long long current_height = (i == count) ? 0 : heights[i];

        while (top > 0 && heights[stack[top - 1]] > current_height) {
            long long height = heights[stack[--top]];
            size_t left_boundary = (top == 0) ? 0 : stack[top - 1] + 1;
            size_t width = i - left_boundary;

            if (width > (size_t)LLONG_MAX ||
                (width > 0 && height > LLONG_MAX / (long long)width)) {
                fprintf(stderr, "Largest rectangle area exceeds the supported range.\n");
                free(stack);
                return false;
            }

            long long area = height * (long long)width;
            if (area > *max_area) {
                *max_area = area;
            }
        }

        if (i < count) {
            stack[top++] = i;
        }
    }

    free(stack);
    return true;
}

int main(void) {
    int count_input;

    if (scanf("%d", &count_input) != 1 || count_input < 0) {
        fprintf(stderr, "Enter a non-negative number of bars.\n");
        return EXIT_FAILURE;
    }

    size_t count = (size_t)count_input;
    if (count > SIZE_MAX / sizeof(long long)) {
        fprintf(stderr, "Histogram is too large.\n");
        return EXIT_FAILURE;
    }

    long long *heights = count > 0
        ? malloc(count * sizeof(*heights))
        : NULL;

    if (count > 0 && heights == NULL) {
        fprintf(stderr, "Failed to allocate memory for histogram heights.\n");
        return EXIT_FAILURE;
    }

    for (size_t i = 0; i < count; i++) {
        if (scanf("%lld", &heights[i]) != 1 || heights[i] < 0) {
            fprintf(stderr, "Bar heights must be non-negative integers.\n");
            free(heights);
            return EXIT_FAILURE;
        }
    }

    long long max_area;
    if (!largest_rectangle(heights, count, &max_area)) {
        free(heights);
        return EXIT_FAILURE;
    }

    printf("Largest rectangle area: %lld\n", max_area);

    free(heights);
    return EXIT_SUCCESS;
}