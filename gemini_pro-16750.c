//GEMINI-pro DATASET v1.0 Category: Educational ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct {
    int x;
    int y;
} point;

typedef struct {
    point start;
    point end;
} line;

typedef struct {
    point center;
    float radius;
} circle;

typedef struct {
    point points[3];
} triangle;

typedef struct {
    point points[4];
} quadrilateral;

int main() {
    // Create a point
    point p1 = {0, 0};

    // Create a line
    line l1 = {p1, {1, 1}};

    // Create a circle
    circle c1 = {p1, 1.0};

    // Create a triangle
    triangle t1 = {{{0, 0}, {1, 0}, {0, 1}}};

    // Create a quadrilateral
    quadrilateral q1 = {{{0, 0}, {1, 0}, {1, 1}, {0, 1}}};

    // Print the point
    printf("Point p1: (%d, %d)\n", p1.x, p1.y);

    // Print the line
    printf("Line l1: (");
    printf("(%d, %d), ", l1.start.x, l1.start.y);
    printf("(%d, %d)", l1.end.x, l1.end.y);
    printf("\n");

    // Print the circle
    printf("Circle c1: (");
    printf("(%d, %d), ", c1.center.x, c1.center.y);
    printf("%f", c1.radius);
    printf("\n");

    // Print the triangle
    printf("Triangle t1: (");
    for (int i = 0; i < 3; i++) {
        printf("(%d, %d), ", t1.points[i].x, t1.points[i].y);
    }
    printf("\n");

    // Print the quadrilateral
    printf("Quadrilateral q1: (");
    for (int i = 0; i < 4; i++) {
        printf("(%d, %d), ", q1.points[i].x, q1.points[i].y);
    }
    printf("\n");

    return 0;
}