#include <limits.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static bool checked_add(long long a, long long b, long long *result) {
    if (b > 0 && a > LLONG_MAX - b) {
        return false;
    }
    *result = a + b;
    return true;
}

static bool dijkstra(const long long *weights, size_t vertices, size_t source) {
    long long *distance = malloc(vertices * sizeof(*distance));
    size_t *predecessor = malloc(vertices * sizeof(*predecessor));
    bool *has_distance = calloc(vertices, sizeof(*has_distance));
    bool *settled = calloc(vertices, sizeof(*settled));
    bool *reachable = calloc(vertices, sizeof(*reachable));
    size_t *queue = malloc(vertices * sizeof(*queue));

    if (distance == NULL || predecessor == NULL || has_distance == NULL ||
        settled == NULL || reachable == NULL || queue == NULL) {
        fprintf(stderr, "Failed to allocate memory for Dijkstra's algorithm.\n");
        free(distance);
        free(predecessor);
        free(has_distance);
        free(settled);
        free(reachable);
        free(queue);
        return false;
    }

    for (size_t i = 0; i < vertices; i++) {
        predecessor[i] = SIZE_MAX;
    }
    distance[source] = 0;
    has_distance[source] = true;

    for (size_t count = 0; count < vertices; count++) {
        size_t current = vertices;
        long long minimum = 0;
        bool found = false;

        for (size_t v = 0; v < vertices; v++) {
            if (!settled[v] && has_distance[v] &&
                (!found || distance[v] < minimum)) {
                current = v;
                minimum = distance[v];
                found = true;
            }
        }

        if (!found) {
            break;
        }

        settled[current] = true;

        for (size_t v = 0; v < vertices; v++) {
            long long weight = weights[current * vertices + v];
            if (weight == LLONG_MAX || settled[v]) {
                continue;
            }

            long long candidate;
            if (!checked_add(distance[current], weight, &candidate)) {
                continue;
            }

            if (!has_distance[v] || candidate < distance[v]) {
                distance[v] = candidate;
                has_distance[v] = true;
                predecessor[v] = current;
            }
        }
    }

    size_t front = 0;
    size_t back = 0;
    reachable[source] = true;
    queue[back++] = source;

    while (front < back) {
        size_t current = queue[front++];

        for (size_t v = 0; v < vertices; v++) {
            if (weights[current * vertices + v] != LLONG_MAX &&
                !reachable[v]) {
                reachable[v] = true;
                queue[back++] = v;
            }
        }
    }

    printf("Shortest paths from vertex %zu:\n", source);
    for (size_t v = 0; v < vertices; v++) {
        printf("%zu: ", v);

        if (has_distance[v]) {
            printf("distance = %lld, predecessor = ", distance[v]);
            if (predecessor[v] == SIZE_MAX) {
                printf("-\n");
            } else {
                printf("%zu\n", predecessor[v]);
            }
        } else if (reachable[v]) {
            printf("distance exceeds the supported range\n");
        } else {
            printf("unreachable\n");
        }
    }

    free(distance);
    free(predecessor);
    free(has_distance);
    free(settled);
    free(reachable);
    free(queue);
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
            weight < 0 || weight == LLONG_MAX) {
            fprintf(stderr, "Invalid edge; weights must be non-negative.\n");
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

    int source_input;
    if (scanf("%d", &source_input) != 1 ||
        source_input < 0 || (size_t)source_input >= vertices) {
        fprintf(stderr, "Invalid source vertex.\n");
        free(weights);
        return EXIT_FAILURE;
    }

    bool success = dijkstra(weights, vertices, (size_t)source_input);
    free(weights);

    return success ? EXIT_SUCCESS : EXIT_FAILURE;
}