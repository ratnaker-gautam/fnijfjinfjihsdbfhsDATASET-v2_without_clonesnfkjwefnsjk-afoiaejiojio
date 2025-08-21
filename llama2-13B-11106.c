//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: random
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

int main() {
    struct point points[N];
    int i;

    srand(time(NULL));

    for (i = 0; i < N; i++) {
        points[i].x = rand() % 100 - 50;
        points[i].y = rand() % 100 - 50;
    }

    for (i = 0; i < N; i++) {
        printf("%d, %d\n", points[i].x, points[i].y);
    }

    for (i = 0; i < N; i++) {
        points[i].x = points[i].x * 2;
    }

    for (i = 0; i < N; i++) {
        printf("%d, %d\n", points[i].x, points[i].y);
    }

    for (i = 0; i < N; i++) {
        points[i].x = points[i].x / 2;
    }

    for (i = 0; i < N; i++) {
        printf("%d, %d\n", points[i].x, points[i].y);
    }

    for (i = 0; i < N; i++) {
        points[i].x = points[i].x + 10;
    }

    for (i = 0; i < N; i++) {
        printf("%d, %d\n", points[i].x, points[i].y);
    }

    for (i = 0; i < N; i++) {
        points[i].x = points[i].x - 10;
    }

    for (i = 0; i < N; i++) {
        printf("%d, %d\n", points[i].x, points[i].y);
    }

    for (i = 0; i < N; i++) {
        points[i].x = points[i].x * 3;
    }

    for (i = 0; i < N; i++) {
        printf("%d, %d\n", points[i].x, points[i].y);
    }

    for (i = 0; i < N; i++) {
        points[i].x = points[i].x / 3;
    }

    for (i = 0; i < N; i++) {
        printf("%d, %d\n", points[i].x, points[i].y);
    }

    return 0;
}