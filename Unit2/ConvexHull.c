#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int x;
    int y;
} Point;

static Point pivot;

static long long cross(Point a, Point b, Point c) {
    long long ab_x = (long long)b.x - a.x;
    long long ab_y = (long long)b.y - a.y;
    long long ac_x = (long long)c.x - a.x;
    long long ac_y = (long long)c.y - a.y;

    return ab_x * ac_y - ab_y * ac_x;
}

static int compare_xy(const void *a, const void *b) {
    const Point *p1 = a;
    const Point *p2 = b;

    if (p1->x != p2->x) {
        return (p1->x > p2->x) - (p1->x < p2->x);
    }
    return (p1->y > p2->y) - (p1->y < p2->y);
}

static long long distance_squared(Point a, Point b) {
    long long dx = (long long)a.x - b.x;
    long long dy = (long long)a.y - b.y;
    return dx * dx + dy * dy;
}

static int compare_polar_angle(const void *a, const void *b) {
    const Point *p1 = a;
    const Point *p2 = b;
    long long turn = cross(pivot, *p1, *p2);

    if (turn != 0) {
        return turn > 0 ? -1 : 1;
    }

    long long d1 = distance_squared(pivot, *p1);
    long long d2 = distance_squared(pivot, *p2);
    return (d1 > d2) - (d1 < d2);
}

static size_t convex_hull(Point *points, size_t n, Point *hull) {
    if (n == 0) {
        return 0;
    }

    qsort(points, n, sizeof(*points), compare_xy);

    size_t unique_count = 1;
    for (size_t i = 1; i < n; i++) {
        if (points[i].x != points[unique_count - 1].x ||
            points[i].y != points[unique_count - 1].y) {
            points[unique_count++] = points[i];
        }
    }

    if (unique_count <= 2) {
        for (size_t i = 0; i < unique_count; i++) {
            hull[i] = points[i];
        }
        return unique_count;
    }

    size_t pivot_index = 0;
    for (size_t i = 1; i < unique_count; i++) {
        if (points[i].y < points[pivot_index].y ||
            (points[i].y == points[pivot_index].y &&
             points[i].x < points[pivot_index].x)) {
            pivot_index = i;
        }
    }

    Point temp = points[0];
    points[0] = points[pivot_index];
    points[pivot_index] = temp;
    pivot = points[0];

    qsort(points + 1, unique_count - 1, sizeof(*points),
          compare_polar_angle);

    size_t hull_size = 0;
    for (size_t i = 0; i < unique_count; i++) {
        while (hull_size >= 2 &&
               cross(hull[hull_size - 2], hull[hull_size - 1], points[i]) <= 0) {
            hull_size--;
        }
        hull[hull_size++] = points[i];
    }

    return hull_size;
}

int main(void) {
    int n;
    if (scanf("%d", &n) != 1 || n < 0) {
        fprintf(stderr, "Expected a non-negative number of points.\n");
        return EXIT_FAILURE;
    }

    if (n == 0) {
        printf("Convex hull has 0 points.\n");
        return EXIT_SUCCESS;
    }

    Point *points = malloc((size_t)n * sizeof(*points));
    Point *hull = malloc((size_t)n * sizeof(*hull));
    if (points == NULL || hull == NULL) {
        fprintf(stderr, "Failed to allocate memory for points.\n");
        free(points);
        free(hull);
        return EXIT_FAILURE;
    }

    for (int i = 0; i < n; i++) {
        if (scanf("%d %d", &points[i].x, &points[i].y) != 2) {
            fprintf(stderr, "Expected x and y coordinates for each point.\n");
            free(points);
            free(hull);
            return EXIT_FAILURE;
        }
    }

    size_t hull_size = convex_hull(points, (size_t)n, hull);

    printf("Convex hull has %zu points:\n", hull_size);
    for (size_t i = 0; i < hull_size; i++) {
        printf("%d %d\n", hull[i].x, hull[i].y);
    }

    free(points);
    free(hull);
    return EXIT_SUCCESS;
}