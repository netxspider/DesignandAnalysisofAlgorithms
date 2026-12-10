#include <limits.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    size_t n;
    const long long *cost;
    const long long *min_out;
    bool *visited;
    size_t *path;
    size_t *best_path;
    long long best_cost;
} Solver;

static bool add_cost(long long a, long long b, long long *result) {
    if (a < 0 || b < 0 || b >= LLONG_MAX - a) {
        return false;
    }

    *result = a + b;
    return true;
}

static void search_tours(
    Solver *solver,
    size_t depth,
    size_t current,
    long long cost_so_far,
    long long remaining_min_out
) {
    if (depth == solver->n) {
        long long return_cost = solver->cost[current * solver->n];
        if (return_cost == LLONG_MAX) {
            return;
        }

        long long total_cost;
        if (!add_cost(cost_so_far, return_cost, &total_cost)) {
            return;
        }

        if (total_cost < solver->best_cost) {
            solver->best_cost = total_cost;
            memcpy(solver->best_path, solver->path,
                   solver->n * sizeof(*solver->path));
        }
        return;
    }

    long long lower_bound;
    if (!add_cost(cost_so_far, solver->min_out[current], &lower_bound) ||
        !add_cost(lower_bound, remaining_min_out, &lower_bound) ||
        lower_bound >= solver->best_cost) {
        return;
    }

    for (size_t next = 1; next < solver->n; next++) {
        long long edge_cost = solver->cost[current * solver->n + next];
        if (solver->visited[next] || edge_cost == LLONG_MAX) {
            continue;
        }

        long long new_cost;
        if (!add_cost(cost_so_far, edge_cost, &new_cost)) {
            continue;
        }

        solver->visited[next] = true;
        solver->path[depth] = next;

        search_tours(
            solver,
            depth + 1,
            next,
            new_cost,
            remaining_min_out - solver->min_out[next]
        );

        solver->visited[next] = false;
    }
}

int main(void) {
    int n_input;

    if (scanf("%d", &n_input) != 1 || n_input <= 0) {
        fprintf(stderr, "Enter a positive number of cities.\n");
        return EXIT_FAILURE;
    }

    size_t n = (size_t)n_input;
    if (n > SIZE_MAX / n) {
        fprintf(stderr, "Cost matrix is too large.\n");
        return EXIT_FAILURE;
    }

    size_t cells = n * n;
    if (cells > SIZE_MAX / sizeof(long long) ||
        n > SIZE_MAX / sizeof(long long) ||
        n > SIZE_MAX / sizeof(size_t)) {
        fprintf(stderr, "Input is too large.\n");
        return EXIT_FAILURE;
    }

    long long *cost = malloc(cells * sizeof(*cost));
    long long *min_out = malloc(n * sizeof(*min_out));
    size_t *path = malloc(n * sizeof(*path));
    size_t *best_path = malloc(n * sizeof(*best_path));
    bool *visited = calloc(n, sizeof(*visited));

    if (cost == NULL || min_out == NULL || path == NULL ||
        best_path == NULL || visited == NULL) {
        fprintf(stderr, "Failed to allocate memory.\n");
        free(cost);
        free(min_out);
        free(path);
        free(best_path);
        free(visited);
        return EXIT_FAILURE;
    }

    bool valid_input = true;
    for (size_t i = 0; i < n && valid_input; i++) {
        for (size_t j = 0; j < n; j++) {
            long long weight;
            if (scanf("%lld", &weight) != 1 ||
                weight < -1 || weight == LLONG_MAX) {
                valid_input = false;
                break;
            }

            cost[i * n + j] = (i == j || weight == -1)
                ? LLONG_MAX
                : weight;
        }
    }

    if (!valid_input) {
        fprintf(stderr, "Invalid cost matrix; use -1 for a missing edge.\n");
        free(cost);
        free(min_out);
        free(path);
        free(best_path);
        free(visited);
        return EXIT_FAILURE;
    }

    for (size_t i = 0; i < n; i++) {
        min_out[i] = LLONG_MAX;

        for (size_t j = 0; j < n; j++) {
            long long edge_cost = cost[i * n + j];
            if (edge_cost < min_out[i]) {
                min_out[i] = edge_cost;
            }
        }

        if (min_out[i] == LLONG_MAX) {
            fprintf(stderr, "No Hamiltonian cycle exists: a city has no outgoing edge.\n");
            free(cost);
            free(min_out);
            free(path);
            free(best_path);
            free(visited);
            return EXIT_FAILURE;
        }
    }

    if (n == 1) {
        printf("Minimum tour cost: 0\nTour: 0 -> 0\n");
        free(cost);
        free(min_out);
        free(path);
        free(best_path);
        free(visited);
        return EXIT_SUCCESS;
    }

    long long remaining_min_out = 0;
    for (size_t i = 1; i < n; i++) {
        if (!add_cost(remaining_min_out, min_out[i], &remaining_min_out)) {
            fprintf(stderr, "Minimum tour cost exceeds the supported range.\n");
            free(cost);
            free(min_out);
            free(path);
            free(best_path);
            free(visited);
            return EXIT_FAILURE;
        }
    }

    Solver solver = {
        .n = n,
        .cost = cost,
        .min_out = min_out,
        .visited = visited,
        .path = path,
        .best_path = best_path,
        .best_cost = LLONG_MAX
    };

    path[0] = 0;
    visited[0] = true;
    search_tours(&solver, 1, 0, 0, remaining_min_out);

    if (solver.best_cost == LLONG_MAX) {
        fprintf(stderr, "No Hamiltonian cycle with a representable cost exists.\n");
        free(cost);
        free(min_out);
        free(path);
        free(best_path);
        free(visited);
        return EXIT_FAILURE;
    }

    printf("Minimum tour cost: %lld\nTour: ", solver.best_cost);
    for (size_t i = 0; i < n; i++) {
        printf("%zu -> ", solver.best_path[i]);
    }
    printf("0\n");

    free(cost);
    free(min_out);
    free(path);
    free(best_path);
    free(visited);
    return EXIT_SUCCESS;
}