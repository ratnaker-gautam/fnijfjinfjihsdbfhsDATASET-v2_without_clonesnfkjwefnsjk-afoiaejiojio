//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define N 10000

struct point {
    int x;
    int y;
};

void generate_random_points(struct point *points, int n) {
    srand(time(NULL));
    for (int i = 0; i < n; i++) {
        points[i].x = rand() % 100 - 50;
        points[i].y = rand() % 100 - 50;
    }
}

int distance(struct point a, struct point b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

void sort_points(struct point *points, int n) {
    qsort(points, n, sizeof(struct point), (int (*)(const void *, const void *)) distance);
}

int main() {
    struct point points[N];
    generate_random_points(points, N);
    sort_points(points, N);

    double start_time = clock();
    for (int i = 0; i < 1000; i++) {
        int matching_pairs = 0;
        for (int j = 0; j < N; j++) {
            for (int k = j + 1; k < N; k++) {
                if (distance(points[j], points[k]) == 0) {
                    matching_pairs++;
                }
            }
        }
        printf("%d matching pairs found in iteration %d\n", matching_pairs, i);
    }

    double end_time = clock();
    double elapsed_time = (end_time - start_time) / CLOCKS_PER_SEC;
    printf("Total time taken: %f seconds\n", elapsed_time);

    return 0;
}