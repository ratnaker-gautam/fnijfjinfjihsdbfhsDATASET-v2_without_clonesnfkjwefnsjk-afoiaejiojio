//Falcon-180B DATASET v1.0 Category: Temperature Converter ; Style: surprised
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
    Circle circle;
    circle.center.x = x;
    circle.center.y = y;
    circle.radius = r;
    return circle;
}

double get_distance(Point p1, Point p2) {
    return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
}

int is_inside_circle(Circle circle, Point point) {
    double distance = get_distance(point, circle.center);
    if (distance <= circle.radius) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    Circle circle = create_circle(0, 0, 5);
    Point point1 = {2, 3};
    Point point2 = {8, 1};

    if (is_inside_circle(circle, point1)) {
        printf("Point 1 is inside the circle.\n");
    } else {
        printf("Point 1 is outside the circle.\n");
    }

    if (is_inside_circle(circle, point2)) {
        printf("Point 2 is inside the circle.\n");
    } else {
        printf("Point 2 is outside the circle.\n");
    }

    return 0;
}