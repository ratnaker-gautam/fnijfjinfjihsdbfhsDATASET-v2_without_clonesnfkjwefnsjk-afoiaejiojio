//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define LOVE 1.0
#define HATE -1.0

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point p1;
    Point p2;
} Line;

typedef struct {
    Line l1;
    Line l2;
} LoveTriangle;

double distance(Point p1, Point p2) {
    return sqrt((p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y));
}

void drawLoveTriangle(LoveTriangle lt) {
    printf("Love Triangle:\n");
    for (int i = 0; i < 2; i++) {
        printf("Line %d: (%f, %f) - (%f, %f)\n", i + 1, lt.l1.p1.x, lt.l1.p1.y, lt.l1.p2.x, lt.l1.p2.y);
    }
}

void updateLoveTriangle(LoveTriangle *lt) {
    for (int i = 0; i < 2; i++) {
        double r = rand() % 100 / 100.0;
        if (r < 0.5) {
            lt->l1.p1.x = lt->l1.p2.x;
            lt->l1.p1.y = lt->l1.p2.y;
        } else {
            lt->l1.p2.x = lt->l1.p1.x;
            lt->l1.p2.y = lt->l1.p1.y;
        }
    }
}

int main() {
    srand(time(NULL));
    LoveTriangle lt;
    lt.l1.p1.x = 0.5;
    lt.l1.p1.y = 0.5;
    lt.l1.p2.x = 1.0;
    lt.l1.p2.y = 0.5;
    lt.l2.p1.x = 0.5;
    lt.l2.p1.y = 1.0;
    lt.l2.p2.x = 1.0;
    lt.l2.p2.y = 1.5;
    updateLoveTriangle(&lt);
    drawLoveTriangle(lt);
    return 0;
}