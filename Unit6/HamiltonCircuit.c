#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static bool find_circuit(
    const unsigned char *adjacency,
    size_t n,
    size_t position,
    size_t *path,
    bool *used
) {
    if (position == n) {
        return adjacency[path[n - 1] * n + path[0]] != 0;
    }

    for (size_t vertex = 1; vertex < n; vertex++) {
        if (adjacency[path[position - 1] * n + vertex] && !used[vertex]) {
            path[position] = vertex;
            used[vertex] = true;

            if (find_circuit(adjacency, n, position + 1, path, used)) {
                return true;
            }

            used[vertex] = false;
        }
    }

    return false;
}

int main(void) {
    int n_input;

    if (scanf("%d", &n_input) != 1 || n_input <= 0) {
        fprintf(stderr, "Enter a positive number of vertices.\n");
        return EXIT_FAILURE;
    }

    size_t n = (size_t)n_input;
    if (n > SIZE_MAX / n) {
        fprintf(stderr, "Graph is too large.\n");
        return EXIT_FAILURE;
    }

    size_t cells = n * n;
    if (cells > SIZE_MAX / sizeof(unsigned char) ||
        n > SIZE_MAX / sizeof(size_t)) {
        fprintf(stderr, "Graph is too large.\n");
        return EXIT_FAILURE;
    }

    unsigned char *adjacency = malloc(cells * sizeof(*adjacency));
    size_t *path = malloc(n * sizeof(*path));
    bool *used = calloc(n, sizeof(*used));

    if (adjacency == NULL || path == NULL || used == NULL) {
        fprintf(stderr, "Failed to allocate memory.\n");
        free(adjacency);
        free(path);
        free(used);
        return EXIT_FAILURE;
    }

    for (size_t i = 0; i < cells; i++) {
        int edge;
        if (scanf("%d", &edge) != 1 || (edge != 0 && edge != 1)) {
            fprintf(stderr, "Adjacency matrix entries must be 0 or 1.\n");
            free(adjacency);
            free(path);
            free(used);
            return EXIT_FAILURE;
        }
        adjacency[i] = (unsigned char)edge;
    }

    path[0] = 0;
    used[0] = true;

    if (find_circuit(adjacency, n, 1, path, used)) {
        printf("Hamiltonian circuit: ");
        for (size_t i = 0; i < n; i++) {
            printf("%zu -> ", path[i]);
        }
        printf("0\n");
    } else {
        printf("No Hamiltonian circuit exists.\n");
    }

    free(adjacency);
    free(path);
    free(used);
    return EXIT_SUCCESS;
}