//Falcon-180B DATASET v1.0 Category: Chess engine ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

#define PI 3.14159265358979323846

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point center;
    double radius;
} Circle;

typedef struct {
    Point start;
    Point end;
} Line;

double distance(Point a, Point b) {
    return sqrt((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y));
}

double circle_area(Circle c) {
    return PI * c.radius * c.radius;
}

double circle_circumference(Circle c) {
    return 2 * PI * c.radius;
}

int line_intersects_circle(Line l, Circle c) {
    Point closest_point = {0, 0};
    double distance_squared = 1e6;

    for (int i = 0; i < 2; i++) {
        Point p = (i == 0)? l.start : l.end;
        double d = distance(p, c.center);

        if (d < distance_squared) {
            distance_squared = d;
            closest_point = p;
        }
    }

    double r = c.radius;
    double d = distance(closest_point, c.center);

    if (d <= r) {
        return 1;
    } else if (d <= r + 1e-6) {
        return 2;
    } else {
        return 0;
    }
}

int main() {
    Circle circle = { {0, 0}, 5 };
    Line line = { {0, 0}, {10, 0} };

    int result = line_intersects_circle(line, circle);

    if (result == 1) {
        printf("Line intersects circle at one point.\n");
    } else if (result == 2) {
        printf("Line is tangent to circle at one point.\n");
    } else {
        printf("Line does not intersect circle.\n");
    }

    return 0;
}