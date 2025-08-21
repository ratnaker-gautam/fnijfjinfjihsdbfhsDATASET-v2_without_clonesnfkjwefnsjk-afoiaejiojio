//Code Llama-13B DATASET v1.0 Category: Geometric algorithms ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.141592653589793

typedef struct {
    double x, y;
} Point;

typedef struct {
    double a, b, c;
} Line;

typedef struct {
    double x1, y1, x2, y2;
} Rectangle;

Point rotate_point(Point p, double angle) {
    return (Point) {
        p.x * cos(angle) - p.y * sin(angle),
        p.x * sin(angle) + p.y * cos(angle)
    };
}

Line create_line(Point p1, Point p2) {
    return (Line) {
        p1.x - p2.x,
        p1.y - p2.y,
        -(p1.x * p2.y - p1.y * p2.x)
    };
}

Rectangle create_rectangle(Point p1, Point p2) {
    return (Rectangle) {
        p1.x,
        p1.y,
        p2.x,
        p2.y
    };
}

double distance(Point p1, Point p2) {
    return sqrt((p2.x - p1.x) * (p2.x - p1.x) + (p2.y - p1.y) * (p2.y - p1.y));
}

double area(Rectangle r) {
    return (r.x2 - r.x1) * (r.y2 - r.y1);
}

double perimeter(Rectangle r) {
    return 2 * (r.x2 - r.x1) + 2 * (r.y2 - r.y1);
}

int main() {
    Point p1 = {0, 0}, p2 = {1, 1};
    Line l = create_line(p1, p2);
    Rectangle r = create_rectangle(p1, p2);

    printf("Distance between (0, 0) and (1, 1): %.2lf\n", distance(p1, p2));
    printf("Area of the rectangle: %.2lf\n", area(r));
    printf("Perimeter of the rectangle: %.2lf\n", perimeter(r));

    return 0;
}