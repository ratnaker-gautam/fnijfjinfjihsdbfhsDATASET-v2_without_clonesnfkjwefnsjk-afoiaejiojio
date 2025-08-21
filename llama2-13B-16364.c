//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define N 100000
#define M 1000

struct point {
    int x;
    int y;
};

void init_points(struct point points[], int n) {
    int i;
    for (i = 0; i < n; i++) {
        points[i].x = rand() % 100;
        points[i].y = rand() % 100;
    }
}

void print_points(struct point points[], int n) {
    int i;
    for (i = 0; i < n; i++) {
        printf("%d, %d\n", points[i].x, points[i].y);
    }
}

void benchmark_sort(struct point points[], int n) {
    int i, j, k;
    struct point temp;

    for (i = 0; i < n; i++) {
        for (j = i + 1; j < n; j++) {
            for (k = j + 1; k < n; k++) {
                if (points[i].x < points[j].x && points[i].x < points[k].x) {
                    temp = points[i];
                    points[i] = points[j];
                    points[j] = points[k];
                    points[k] = temp;
                }
            }
        }
    }
}

int main() {
    int i, j, n;
    struct point points[N];

    srand(time(NULL));

    // Initialize points
    init_points(points, N);

    // Print initial points
    print_points(points, N);

    // Benchmark sort
    benchmark_sort(points, N);

    // Print sorted points
    print_points(points, N);

    return 0;
}