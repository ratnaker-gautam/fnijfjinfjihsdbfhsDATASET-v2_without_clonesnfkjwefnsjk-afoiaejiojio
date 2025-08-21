//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <inttypes.h>
#include <math.h>

#define N 100000
#define M 1000

struct point {
    int x;
    int y;
};

struct point_array {
    struct point arr[N];
};

void init_points(struct point_array *pa) {
    int i;
    for (i = 0; i < N; i++) {
        pa->arr[i].x = i % 10;
        pa->arr[i].y = i / 10;
    }
}

void add_points(struct point_array *pa, int x, int y) {
    int i;
    for (i = 0; i < N; i++) {
        if (pa->arr[i].x == x && pa->arr[i].y == y) {
            return; // already exists
        }
    }
    pa->arr[i].x = x;
    pa->arr[i].y = y;
}

void print_points(struct point_array *pa) {
    int i;
    for (i = 0; i < N; i++) {
        printf("%d, %d ", pa->arr[i].x, pa->arr[i].y);
    }
    printf("\n");
}

int main() {
    struct point_array pa;
    init_points(&pa);

    int i, j, k;
    for (i = 0; i < M; i++) {
        for (j = 0; j < M; j++) {
            for (k = 0; k < M; k++) {
                add_points(&pa, i * 10 + j, k * 10 + i);
            }
        }
    }

    print_points(&pa);

    return 0;
}