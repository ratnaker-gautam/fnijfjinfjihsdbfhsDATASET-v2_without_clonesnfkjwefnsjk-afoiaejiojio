//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point center;
    double radius;
} Circle;

Circle create_circle(double x, double y, double r) {
    Circle c;
    c.center.x = x;
    c.center.y = y;
    c.radius = r;
    return c;
}

int is_point_in_circle(Circle c, Point p) {
    double dx = p.x - c.center.x;
    double dy = p.y - c.center.y;
    double distance = sqrt(dx*dx + dy*dy);
    if (distance <= c.radius) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    int n;
    scanf("%d", &n);
    Circle circle = create_circle(0, 0, 0);
    Point points[n];
    for (int i = 0; i < n; i++) {
        scanf("%lf %lf", &points[i].x, &points[i].y);
        if (is_point_in_circle(circle, points[i])) {
            puts("Point is in the circle");
        } else {
            puts("Point is not in the circle");
        }
    }
    return 0;
}