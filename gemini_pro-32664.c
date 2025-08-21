//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define EPS 1e-9

typedef struct {
    double x, y;
} Point;

typedef struct {
    Point p1, p2;
} Line;

typedef struct {
    Point p;
    double r;
} Circle;

int main() {
    Point p1 = {0, 0};
    Point p2 = {1, 1};
    Line line = {p1, p2};
    Circle circle = {{0.5, 0.5}, 0.5};

    // Check if a point is on a line
    if (fabs(line.p1.x - line.p2.x) < EPS) {
        if (fabs(p1.x - line.p1.x) < EPS) {
            printf("Point (%lf, %lf) is on the line.\n", p1.x, p1.y);
        } else {
            printf("Point (%lf, %lf) is not on the line.\n", p1.x, p1.y);
        }
    } else {
        double slope = (line.p2.y - line.p1.y) / (line.p2.x - line.p1.x);
        double y_intercept = line.p1.y - slope * line.p1.x;
        if (fabs(p1.y - (slope * p1.x + y_intercept)) < EPS) {
            printf("Point (%lf, %lf) is on the line.\n", p1.x, p1.y);
        } else {
            printf("Point (%lf, %lf) is not on the line.\n", p1.x, p1.y);
        }
    }

    // Check if a point is inside a circle
    if (sqrt((p1.x - circle.p.x) * (p1.x - circle.p.x) + (p1.y - circle.p.y) * (p1.y - circle.p.y)) < circle.r) {
        printf("Point (%lf, %lf) is inside the circle.\n", p1.x, p1.y);
    } else {
        printf("Point (%lf, %lf) is outside the circle.\n", p1.x, p1.y);
    }

    return 0;
}