#include <stdio.h>
#include <string.h>

static void expand_from_center(
    const char *text,
    size_t length,
    size_t left,
    size_t right,
    size_t *best_start,
    size_t *best_length
) {
    while (text[left] == text[right]) {
        size_t current_length = right - left + 1;

        if (current_length > *best_length) {
            *best_start = left;
            *best_length = current_length;
        }

        if (left == 0 || right == length - 1) {
            break;
        }

        left--;
        right++;
    }
}

int main(void) {
    const char *text = "babad";
    size_t length = strlen(text);
    size_t best_start = 0;
    size_t best_length = 0;

    for (size_t center = 0; center < length; center++) {
        expand_from_center(
            text, length, center, center, &best_start, &best_length
        );

        if (center + 1 < length) {
            expand_from_center(
                text, length, center, center + 1, &best_start, &best_length
            );
        }
    }

    printf("Longest palindromic substring: ");
    fwrite(text + best_start, sizeof(char), best_length, stdout);
    printf("\nLength: %zu\n", best_length);

    return 0;
}