//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point p1, p2, p3, p4;
} Quadrilateral;

typedef struct {
    Point center;
    double side;
} Circle;

void drawQuadrilateral(Quadrilateral q) {
    printf("Quadrilateral:\n");
    printf("(%.2f, %.2f) -> (%.2f, %.2f) -> (%.2f, %.2f) -> (%.2f, %.2f) -> (%.2f, %.2f)\n",
           q.p1.x, q.p1.y, q.p2.x, q.p2.y, q.p3.x, q.p3.y, q.p4.x, q.p4.y);
}

void drawCircle(Circle c) {
    printf("Circle:\n");
    printf("Center: (%.2f, %.2f)\n", c.center.x, c.center.y);
    printf("Radius: %.2f\n", c.side);
}

Quadrilateral createQuadrilateral() {
    Quadrilateral q;
    q.p1.x = rand() % 100;
    q.p1.y = rand() % 100;
    q.p2.x = rand() % 100;
    q.p2.y = rand() % 100;
    q.p3.x = rand() % 100;
    q.p3.y = rand() % 100;
    q.p4.x = rand() % 100;
    q.p4.y = rand() % 100;
    return q;
}

Circle createCircle() {
    Circle c;
    c.center.x = rand() % 100;
    c.center.y = rand() % 100;
    c.side = rand() % 50 + 1;
    return c;
}

int main() {
    srand(time(NULL));
    Quadrilateral q = createQuadrilateral();
    Circle c = createCircle();
    drawQuadrilateral(q);
    drawCircle(c);
    return 0;
}