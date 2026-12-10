#include <stdio.h>
#include <string.h>

void naive_string_match(const char *pattern, const char *text) {
    size_t m = strlen(pattern);
    size_t n = strlen(text);

    if (m > n) {
        return;
    }

    for (size_t i = 0; i <= n - m; i++) {
        size_t j = 0;

        while (j < m && text[i + j] == pattern[j]) {
            j++;
        }

        if (j == m) {
            printf("Pattern found at index %zu\n", i);
        }
    }
}

int main(void) {
    const char *text = "AABAACAADAABAABA";
    const char *pattern = "AABA";

    naive_string_match(pattern, text);
    return 0;
}