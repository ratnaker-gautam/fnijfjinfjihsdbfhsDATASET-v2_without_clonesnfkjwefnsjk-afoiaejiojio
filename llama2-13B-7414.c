//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define N 100
#define M 5
#define K 3

typedef struct {
    int x;
    int y;
} point_t;

point_t points[N];
int count = 0;

void init() {
    int i;
    for (i = 0; i < N; i++) {
        points[i].x = rand() % 10 - 5;
        points[i].y = rand() % 10 - 5;
        count++;
    }
}

void print() {
    int i;
    for (i = 0; i < N; i++) {
        printf("%d, %d ", points[i].x, points[i].y);
        if (i % M == 0 && i != 0) {
            printf("|\n");
        }
    }
    printf("|\n");
}

void move() {
    int i;
    for (i = 0; i < N; i++) {
        points[i].x += (rand() % K == 0) ? 1 : -1;
        points[i].y += (rand() % K == 0) ? 1 : -1;
    }
}

int main() {
    srand(time(NULL));
    init();
    for (int i = 0; i < 10; i++) {
        move();
        print();
    }
    return 0;
}