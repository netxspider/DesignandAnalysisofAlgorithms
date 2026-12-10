#include <limits.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    size_t u;
    size_t v;
    long long weight;
} Edge;

static int compare_edges(const void *a, const void *b) {
    const Edge *e1 = a;
    const Edge *e2 = b;

    if (e1->weight != e2->weight) {
        return (e1->weight > e2->weight) - (e1->weight < e2->weight);
    }
    if (e1->u != e2->u) {
        return (e1->u > e2->u) - (e1->u < e2->u);
    }
    return (e1->v > e2->v) - (e1->v < e2->v);
}

static size_t find_root(size_t *parent, size_t vertex) {
    if (parent[vertex] != vertex) {
        parent[vertex] = find_root(parent, parent[vertex]);
    }
    return parent[vertex];
}

static bool union_sets(size_t *parent, size_t *rank, size_t a, size_t b) {
    size_t root_a = find_root(parent, a);
    size_t root_b = find_root(parent, b);

    if (root_a == root_b) {
        return false;
    }

    if (rank[root_a] < rank[root_b]) {
        parent[root_a] = root_b;
    } else if (rank[root_a] > rank[root_b]) {
        parent[root_b] = root_a;
    } else {
        parent[root_b] = root_a;
        rank[root_a]++;
    }

    return true;
}

static bool checked_add(long long a, long long b, long long *result) {
    if ((b > 0 && a > LLONG_MAX - b) ||
        (b < 0 && a < LLONG_MIN - b)) {
        return false;
    }

    *result = a + b;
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
    size_t edge_count = (size_t)edge_count_input;

    if (edge_count > SIZE_MAX / sizeof(Edge) ||
        vertices > SIZE_MAX / sizeof(size_t)) {
        fprintf(stderr, "Graph is too large.\n");
        return EXIT_FAILURE;
    }

    size_t max_mst_edges = vertices - 1;
    if (max_mst_edges > SIZE_MAX / sizeof(Edge)) {
        fprintf(stderr, "Graph is too large.\n");
        return EXIT_FAILURE;
    }

    Edge *edges = edge_count > 0
        ? malloc(edge_count * sizeof(*edges))
        : NULL;
    Edge *mst = max_mst_edges > 0
        ? malloc(max_mst_edges * sizeof(*mst))
        : NULL;
    size_t *parent = malloc(vertices * sizeof(*parent));
    size_t *rank = calloc(vertices, sizeof(*rank));

    if ((edge_count > 0 && edges == NULL) ||
        (max_mst_edges > 0 && mst == NULL) ||
        parent == NULL || rank == NULL) {
        fprintf(stderr, "Failed to allocate memory.\n");
        free(edges);
        free(mst);
        free(parent);
        free(rank);
        return EXIT_FAILURE;
    }

    for (size_t i = 0; i < edge_count; i++) {
        int u_input;
        int v_input;
        long long weight;

        if (scanf("%d %d %lld", &u_input, &v_input, &weight) != 3 ||
            u_input < 0 || v_input < 0 ||
            (size_t)u_input >= vertices || (size_t)v_input >= vertices) {
            fprintf(stderr, "Invalid edge; endpoints must be between 0 and V-1.\n");
            free(edges);
            free(mst);
            free(parent);
            free(rank);
            return EXIT_FAILURE;
        }

        edges[i] = (Edge){(size_t)u_input, (size_t)v_input, weight};
    }

    for (size_t i = 0; i < vertices; i++) {
        parent[i] = i;
    }

    if (edge_count > 1) {
        qsort(edges, edge_count, sizeof(*edges), compare_edges);
    }

    size_t mst_size = 0;
    long long total_weight = 0;

    for (size_t i = 0; i < edge_count && mst_size < max_mst_edges; i++) {
        if (union_sets(parent, rank, edges[i].u, edges[i].v)) {
            long long new_total;
            if (!checked_add(total_weight, edges[i].weight, &new_total)) {
                fprintf(stderr, "MST weight exceeds the supported range.\n");
                free(edges);
                free(mst);
                free(parent);
                free(rank);
                return EXIT_FAILURE;
            }

            total_weight = new_total;
            mst[mst_size++] = edges[i];
        }
    }

    if (mst_size != max_mst_edges) {
        fprintf(stderr, "The graph is disconnected; no MST exists.\n");
        free(edges);
        free(mst);
        free(parent);
        free(rank);
        return EXIT_FAILURE;
    }

    printf("Minimum Spanning Tree edges:\n");
    for (size_t i = 0; i < mst_size; i++) {
        printf("%zu - %zu (weight %lld)\n",
               mst[i].u, mst[i].v, mst[i].weight);
    }
    printf("Total weight: %lld\n", total_weight);

    free(edges);
    free(mst);
    free(parent);
    free(rank);
    return EXIT_SUCCESS;
}