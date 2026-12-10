#include <limits.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static bool checked_add(long long a, long long b, long long *result) {
    if ((b > 0 && a > LLONG_MAX - b) ||
        (b < 0 && a < LLONG_MIN - b)) {
        return false;
    }

    *result = a + b;
    return true;
}

static bool prim_mst(const long long *weights, size_t vertices) {
    long long *key = malloc(vertices * sizeof(*key));
    size_t *parent = malloc(vertices * sizeof(*parent));
    bool *in_mst = calloc(vertices, sizeof(*in_mst));

    if (key == NULL || parent == NULL || in_mst == NULL) {
        fprintf(stderr, "Failed to allocate memory for Prim's algorithm.\n");
        free(key);
        free(parent);
        free(in_mst);
        return false;
    }

    for (size_t i = 0; i < vertices; i++) {
        key[i] = LLONG_MAX;
        parent[i] = SIZE_MAX;
    }
    key[0] = 0;

    long long total_weight = 0;

    for (size_t count = 0; count < vertices; count++) {
        size_t current = vertices;
        long long minimum = LLONG_MAX;

        for (size_t v = 0; v < vertices; v++) {
            if (!in_mst[v] && key[v] < minimum) {
                minimum = key[v];
                current = v;
            }
        }

        if (current == vertices) {
            fprintf(stderr, "The graph is disconnected; no MST exists.\n");
            free(key);
            free(parent);
            free(in_mst);
            return false;
        }

        in_mst[current] = true;

        if (parent[current] != SIZE_MAX &&
            !checked_add(total_weight, key[current], &total_weight)) {
            fprintf(stderr, "MST weight exceeds the supported range.\n");
            free(key);
            free(parent);
            free(in_mst);
            return false;
        }

        for (size_t v = 0; v < vertices; v++) {
            long long weight = weights[current * vertices + v];
            if (!in_mst[v] && weight != LLONG_MAX && weight < key[v]) {
                key[v] = weight;
                parent[v] = current;
            }
        }
    }

    printf("Minimum Spanning Tree edges:\n");
    for (size_t v = 1; v < vertices; v++) {
        printf("%zu - %zu (weight %lld)\n", parent[v], v, key[v]);
    }
    printf("Total weight: %lld\n", total_weight);

    free(key);
    free(parent);
    free(in_mst);
    return true;
}

int main(void) {
    int vertex_count_input;
    int edge_count_input;

    if (scanf("%d %d", &vertex_count_input, &edge_count_input) != 2 ||
        vertex_count_input <= 0 || edge_count_input < 0) {
        fprintf(stderr, "Enter a positive vertex count and non-negative edge count.\n");
        return EXIT_FAILURE;
    }

    size_t vertices = (size_t)vertex_count_input;
    size_t edges = (size_t)edge_count_input;

    if (vertices > SIZE_MAX / vertices) {
        fprintf(stderr, "Graph is too large.\n");
        return EXIT_FAILURE;
    }

    size_t cells = vertices * vertices;
    if (cells > SIZE_MAX / sizeof(long long) ||
        vertices > SIZE_MAX / sizeof(long long) ||
        vertices > SIZE_MAX / sizeof(size_t)) {
        fprintf(stderr, "Graph is too large.\n");
        return EXIT_FAILURE;
    }

    long long *weights = malloc(cells * sizeof(*weights));
    if (weights == NULL) {
        fprintf(stderr, "Failed to allocate memory for the graph.\n");
        return EXIT_FAILURE;
    }

    for (size_t i = 0; i < cells; i++) {
        weights[i] = LLONG_MAX;
    }

    for (size_t i = 0; i < edges; i++) {
        int u_input;
        int v_input;
        long long weight;

        if (scanf("%d %d %lld", &u_input, &v_input, &weight) != 3 ||
            u_input < 0 || v_input < 0 ||
            (size_t)u_input >= vertices || (size_t)v_input >= vertices ||
            weight == LLONG_MAX) {
            fprintf(stderr, "Invalid edge or weight.\n");
            free(weights);
            return EXIT_FAILURE;
        }

        size_t u = (size_t)u_input;
        size_t v = (size_t)v_input;

        if (weight < weights[u * vertices + v]) {
            weights[u * vertices + v] = weight;
            weights[v * vertices + u] = weight;
        }
    }

    bool success = prim_mst(weights, vertices);
    free(weights);

    return success ? EXIT_SUCCESS : EXIT_FAILURE;
}