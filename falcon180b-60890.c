//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define LEN 100
#define G 9.8

struct particle {
    float x, y, vx, vy;
};

void init(struct particle *p) {
    for (int i = 0; i < LEN; i++) {
        p[i].x = (float)i;
        p[i].vx = 0;
        p[i].y = 0;
        p[i].vy = 0;
    }
}

void update(struct particle *p) {
    for (int i = 0; i < LEN; i++) {
        p[i].vy += G;
        p[i].vx = p[i].vx + p[i].vy;
        p[i].x = p[i].x + p[i].vx;
        p[i].y = p[i].y + p[i].vy;
    }
}

void print(struct particle *p) {
    for (int i = 0; i < LEN; i++) {
        printf("%.2f ", p[i].x);
    }
    printf("\n");
}

int main() {
    struct particle p[LEN];
    init(p);
    printf("Initial state:\n");
    print(p);

    for (int i = 0; i < 1000; i++) {
        update(p);
        printf("State after %d steps:\n", i);
        print(p);
    }

    return 0;
}