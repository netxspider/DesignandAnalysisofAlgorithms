#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    size_t vertex;
    size_t next_neighbor;
} DfsFrame;

static bool dfs(const unsigned char *adjacency, size_t vertices, size_t start) {
    bool *visited = calloc(vertices, sizeof(*visited));
    DfsFrame *stack = malloc(vertices * sizeof(*stack));

    if (visited == NULL || stack == NULL) {
        fprintf(stderr, "Failed to allocate memory for DFS.\n");
        free(visited);
        free(stack);
        return false;
    }

    size_t top = 0;
    visited[start] = true;
    printf("DFS traversal: %zu ", start);
    stack[top++] = (DfsFrame){start, 0};

    while (top > 0) {
        DfsFrame *frame = &stack[top - 1];

        while (frame->next_neighbor < vertices &&
               (!adjacency[frame->vertex * vertices + frame->next_neighbor] ||
                visited[frame->next_neighbor])) {
            frame->next_neighbor++;
        }

        if (frame->next_neighbor == vertices) {
            top--;
            continue;
        }

        size_t neighbor = frame->next_neighbor++;
        visited[neighbor] = true;
        printf("%zu ", neighbor);
        stack[top++] = (DfsFrame){neighbor, 0};
    }

    printf("\n");
    free(visited);
    free(stack);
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
    if (cells > SIZE_MAX / sizeof(unsigned char) ||
        vertices > SIZE_MAX / sizeof(DfsFrame)) {
        fprintf(stderr, "Graph is too large.\n");
        return EXIT_FAILURE;
    }

    unsigned char *adjacency = calloc(cells, sizeof(*adjacency));
    if (adjacency == NULL) {
        fprintf(stderr, "Failed to allocate memory for the graph.\n");
        return EXIT_FAILURE;
    }

    for (size_t i = 0; i < edges; i++) {
        int u_input;
        int v_input;

        if (scanf("%d %d", &u_input, &v_input) != 2 ||
            u_input < 0 || v_input < 0 ||
            (size_t)u_input >= vertices || (size_t)v_input >= vertices) {
            fprintf(stderr, "Invalid edge; endpoints must be between 0 and V-1.\n");
            free(adjacency);
            return EXIT_FAILURE;
        }

        size_t u = (size_t)u_input;
        size_t v = (size_t)v_input;
        adjacency[u * vertices + v] = 1;
        adjacency[v * vertices + u] = 1;
    }

    int start_input;
    if (scanf("%d", &start_input) != 1 ||
        start_input < 0 || (size_t)start_input >= vertices) {
        fprintf(stderr, "Invalid starting vertex.\n");
        free(adjacency);
        return EXIT_FAILURE;
    }

    bool success = dfs(adjacency, vertices, (size_t)start_input);
    free(adjacency);

    return success ? EXIT_SUCCESS : EXIT_FAILURE;
}