//MISTRAL-7B DATASET v1.0 Category: Geometric algorithms ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double x, y;
} Point;

typedef struct {
    Point p1, p2, p3;
} Triangle;

Triangle triangle;

void rotate_triangle(double angle) {
    double x1, y1, x2, y2, x3, y3, cos_angle, sin_angle;

    x1 = triangle.p1.x;
    y1 = triangle.p1.y;

    x2 = triangle.p2.x;
    y2 = triangle.p2.y;

    x3 = triangle.p3.x;
    y3 = triangle.p3.y;

    cos_angle = cos(angle);
    sin_angle = sin(angle);

    triangle.p1.x = (x1 * cos_angle) - (y1 * sin_angle);
    triangle.p1.y = (x1 * sin_angle) + (y1 * cos_angle);

    triangle.p2.x = (x2 * cos_angle) - (y2 * sin_angle);
    triangle.p2.y = (x2 * sin_angle) + (y2 * cos_angle);

    triangle.p3.x = (x3 * cos_angle) - (y3 * sin_angle);
    triangle.p3.y = (x3 * sin_angle) + (y3 * cos_angle);
}

int main() {
    triangle.p1.x = 1.0;
    triangle.p1.y = 1.0;
    triangle.p2.x = 2.0;
    triangle.p2.y = 0.0;
    triangle.p3.x = 3.0;
    triangle.p3.y = 1.0;

    rotate_triangle(M_PI / 2.0);

    printf("Point 1: (%lf, %lf)\n", triangle.p1.x, triangle.p1.y);
    printf("Point 2: (%lf, %lf)\n", triangle.p2.x, triangle.p2.y);
    printf("Point 3: (%lf, %lf)\n", triangle.p3.x, triangle.p3.y);

    return 0;
}