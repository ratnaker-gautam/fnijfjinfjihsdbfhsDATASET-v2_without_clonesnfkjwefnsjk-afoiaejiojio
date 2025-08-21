//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define N 100000
#define M 1000

struct point {
    int x;
    int y;
};

void init_points(struct point* points, int n) {
    int i;
    for (i = 0; i < n; i++) {
        points[i].x = rand() % 1000 - 500;
        points[i].y = rand() % 1000 - 500;
    }
}

void print_points(struct point* points, int n) {
    int i;
    for (i = 0; i < n; i++) {
        printf("%d, %d\n", points[i].x, points[i].y);
    }
}

void benchmark_sort(struct point* points, int n) {
    int i, j, min_idx;
    for (i = 0; i < n - 1; i++) {
        min_idx = i;
        for (j = i + 1; j < n; j++) {
            if (points[j].x < points[min_idx].x) {
                min_idx = j;
            }
        }
        if (min_idx != i) {
            swap(&points[i], &points[min_idx]);
        }
    }
}

void swap(struct point* a, struct point* b) {
    int temp = a->x;
    a->x = b->x;
    b->x = temp;
    temp = a->y;
    a->y = b->y;
    b->y = temp;
}

int main() {
    struct point* points;
    int n;

    srand(time(NULL));

    n = N;
    points = malloc(n * sizeof(struct point));
    init_points(points, n);

    clock_t start, end;
    double diff;

    start = clock();
    benchmark_sort(points, n);
    end = clock();
    diff = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Sorting took %f seconds\n", diff);

    free(points);

    return 0;
}