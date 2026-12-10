#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static void print_board(const size_t *queen_column, size_t n, unsigned long long solution) {
    printf("Solution %llu:\n", solution);

    for (size_t row = 0; row < n; row++) {
        for (size_t col = 0; col < n; col++) {
            printf("%c ", queen_column[row] == col ? 'Q' : '.');
        }
        printf("\n");
    }
    printf("\n");
}

static void place_queens(
    size_t row,
    size_t n,
    size_t *queen_column,
    bool *used_columns,
    bool *used_diagonal_down,
    bool *used_diagonal_up,
    unsigned long long *solutions
) {
    if (row == n) {
        (*solutions)++;
        print_board(queen_column, n, *solutions);
        return;
    }

    for (size_t col = 0; col < n; col++) {
        size_t diagonal_down = row + col;
        size_t diagonal_up = row + (n - 1 - col);

        if (used_columns[col] ||
            used_diagonal_down[diagonal_down] ||
            used_diagonal_up[diagonal_up]) {
            continue;
        }

        queen_column[row] = col;
        used_columns[col] = true;
        used_diagonal_down[diagonal_down] = true;
        used_diagonal_up[diagonal_up] = true;

        place_queens(
            row + 1,
            n,
            queen_column,
            used_columns,
            used_diagonal_down,
            used_diagonal_up,
            solutions
        );

        used_columns[col] = false;
        used_diagonal_down[diagonal_down] = false;
        used_diagonal_up[diagonal_up] = false;
    }
}

int main(void) {
    int n_input;

    if (scanf("%d", &n_input) != 1 || n_input <= 0) {
        fprintf(stderr, "Enter a positive board size.\n");
        return EXIT_FAILURE;
    }

    size_t n = (size_t)n_input;
    if (n > SIZE_MAX / 2 + 1) {
        fprintf(stderr, "Board size is too large.\n");
        return EXIT_FAILURE;
    }

    size_t diagonal_count = 2 * n - 1;

    if (n > SIZE_MAX / sizeof(size_t) ||
        diagonal_count > SIZE_MAX / sizeof(bool)) {
        fprintf(stderr, "Board size is too large.\n");
        return EXIT_FAILURE;
    }

    size_t *queen_column = malloc(n * sizeof(*queen_column));
    bool *used_columns = calloc(n, sizeof(*used_columns));
    bool *used_diagonal_down = calloc(diagonal_count, sizeof(*used_diagonal_down));
    bool *used_diagonal_up = calloc(diagonal_count, sizeof(*used_diagonal_up));

    if (queen_column == NULL || used_columns == NULL ||
        used_diagonal_down == NULL || used_diagonal_up == NULL) {
        fprintf(stderr, "Failed to allocate memory for the board.\n");
        free(queen_column);
        free(used_columns);
        free(used_diagonal_down);
        free(used_diagonal_up);
        return EXIT_FAILURE;
    }

    unsigned long long solutions = 0;
    place_queens(
        0,
        n,
        queen_column,
        used_columns,
        used_diagonal_down,
        used_diagonal_up,
        &solutions
    );

    if (solutions == 0) {
        printf("No solutions exist for a %zu x %zu board.\n", n, n);
    } else {
        printf("Total solutions: %llu\n", solutions);
    }

    free(queen_column);
    free(used_columns);
    free(used_diagonal_down);
    free(used_diagonal_up);
    return EXIT_SUCCESS;
}