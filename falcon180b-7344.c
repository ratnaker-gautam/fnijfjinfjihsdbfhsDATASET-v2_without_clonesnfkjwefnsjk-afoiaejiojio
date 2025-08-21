//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: real-life
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define MAX 100

struct Point {
    int x;
    int y;
};

struct Line {
    struct Point start;
    struct Point end;
};

struct Triangle {
    struct Point p1;
    struct Point p2;
    struct Point p3;
};

int getDistance(struct Point p1, struct Point p2) {
    return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
}

int getArea(struct Triangle t) {
    int d1 = getDistance(t.p1, t.p2);
    int d2 = getDistance(t.p2, t.p3);
    int d3 = getDistance(t.p3, t.p1);
    int s = (d1 + d2 + d3) / 2;
    return sqrt(s * (s - d1) * (s - d2) * (s - d3));
}

int getPerimeter(struct Triangle t) {
    int d1 = getDistance(t.p1, t.p2);
    int d2 = getDistance(t.p2, t.p3);
    int d3 = getDistance(t.p3, t.p1);
    return d1 + d2 + d3;
}

void printTriangle(struct Triangle t) {
    printf("Triangle with points (%d, %d), (%d, %d), (%d, %d)\n", t.p1.x, t.p1.y, t.p2.x, t.p2.y, t.p3.x, t.p3.y);
    printf("Area: %d\n", getArea(t));
    printf("Perimeter: %d\n", getPerimeter(t));
}

int main() {
    struct Point p1 = {0, 0};
    struct Point p2 = {3, 4};
    struct Point p3 = {6, 0};
    struct Triangle t = {p1, p2, p3};
    printTriangle(t);
    return 0;
}