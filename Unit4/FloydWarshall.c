#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static bool checked_add(long long a, long long b, long long *result) {
    if ((b > 0 && a > LLONG_MAX - b) ||
        (b < 0 && a < LLONG_MIN - b)) {
        return false;
    }

    *result = a + b;
    return *result != LLONG_MAX;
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
    if (cells > SIZE_MAX / sizeof(long long)) {
        fprintf(stderr, "Graph is too large.\n");
        return EXIT_FAILURE;
    }

    long long *distance = malloc(cells * sizeof(*distance));
    if (distance == NULL) {
        fprintf(stderr, "Failed to allocate memory for the graph.\n");
        return EXIT_FAILURE;
    }

    for (size_t i = 0; i < cells; i++) {
        distance[i] = LLONG_MAX;
    }
    for (size_t i = 0; i < vertices; i++) {
        distance[i * vertices + i] = 0;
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
            free(distance);
            return EXIT_FAILURE;
        }

        size_t u = (size_t)u_input;
        size_t v = (size_t)v_input;
        size_t index = u * vertices + v;

        if (weight < distance[index]) {
            distance[index] = weight;
        }
    }

    for (size_t k = 0; k < vertices; k++) {
        for (size_t i = 0; i < vertices; i++) {
            long long to_k = distance[i * vertices + k];
            if (to_k == LLONG_MAX) {
                continue;
            }

            for (size_t j = 0; j < vertices; j++) {
                long long from_k = distance[k * vertices + j];
                if (from_k == LLONG_MAX) {
                    continue;
                }

                long long candidate;
                if (!checked_add(to_k, from_k, &candidate)) {
                    fprintf(stderr, "A path distance exceeds the supported range.\n");
                    free(distance);
                    return EXIT_FAILURE;
                }

                size_t index = i * vertices + j;
                if (candidate < distance[index]) {
                    distance[index] = candidate;
                }
            }
        }
    }

    for (size_t i = 0; i < vertices; i++) {
        if (distance[i * vertices + i] < 0) {
            fprintf(stderr, "Negative cycle detected; shortest paths are undefined.\n");
            free(distance);
            return EXIT_FAILURE;
        }
    }

    printf("All-pairs shortest distances:\n");
    for (size_t i = 0; i < vertices; i++) {
        for (size_t j = 0; j < vertices; j++) {
            long long value = distance[i * vertices + j];
            if (value == LLONG_MAX) {
                printf("INF");
            } else {
                printf("%lld", value);
            }

            if (j + 1 < vertices) {
                printf(" ");
            }
        }
        printf("\n");
    }

    free(distance);
    return EXIT_SUCCESS;
}