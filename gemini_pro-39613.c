//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: shocked
#include <stdio.h>
#include <math.h>

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point a;
    Point b;
} Line;

typedef struct {
    Point center;
    double radius;
} Circle;

typedef struct {
    Point a;
    Point b;
    Point c;
} Triangle;

Point min_point(Point a, Point b) {
    if (a.x < b.x && a.y < b.y) {
        return a;
    } else if (b.x < a.x && b.y < a.y) {
        return b;
    } else if (a.x < b.x) {
        return a;
    } else if (a.y < b.y) {
        return a;
    }
    return b;
}

Point max_point(Point a, Point b) {
    if (a.x > b.x && a.y > b.y) {
        return a;
    } else if (b.x > a.x && b.y > a.y) {
        return b;
    } else if (a.x > b.x) {
        return a;
    } else if (a.y > b.y) {
        return a;
    }
    return b;
}

double dist(Point a, Point b) {
    return sqrt((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y));
}

double cross_product(Point a, Point b, Point c) {
    return (a.x - c.x) * (b.y - c.y) - (a.y - c.y) * (b.x - c.x);
}

double distance_between_points(Point a, Point b) {
    return sqrt((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y));
}

double circumcircle_radius(Point a, Point b, Point c) {
    double d = distance_between_points(a, b);
    double e = distance_between_points(b, c);
    double f = distance_between_points(c, a);
    double s = (d + e + f) / 2;
    double r = sqrt((s - d) * (s - e) * (s - f) / s);
    return r;
}

double area_triangle(Point a, Point b, Point c) {
    return 0.5 * fabs(cross_product(a, b, c));
}

int main(void) {
    Point a = {1.0, 2.0};
    Point b = {3.0, 4.0};
    Point c = {5.0, 6.0};
    printf("The minimum point is (%f, %f)\n", min_point(a, b).x, min_point(a, b).y);
    printf("The maximum point is (%f, %f)\n", max_point(a, b).x, max_point(a, b).y);
    printf("The distance between points a and b is %f\n", dist(a, b));
    printf("The cross product of points a, b, and c is %f\n", cross_product(a, b, c));
    printf("The circumcircle radius of triangle abc is %f\n", circumcircle_radius(a, b, c));
    printf("The area of triangle abc is %f\n", area_triangle(a, b, c));
    return 0;
}