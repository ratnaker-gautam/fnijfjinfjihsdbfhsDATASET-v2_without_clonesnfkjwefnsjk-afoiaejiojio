//MISTRAL-7B DATASET v1.0 Category: Geometric algorithms ; Style: unmistakable
#include <stdio.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x, y;
} Point;

typedef struct {
    Point center;
    double radius;
} Circle;

double distance(Point p1, Point p2) {
    double dx = p1.x - p2.x;
    double dy = p1.y - p2.y;
    return sqrt(dx * dx + dy * dy);
}

void circles_intersect(Circle c1, Circle c2, Point *p1, Point *p2) {
    double a = c1.radius * c1.radius;
    double b = 2 * (c1.radius * c2.radius - a);
    double c = c2.radius * c2.radius - a;

    double discriminant = b * b - 4 * c;

    if (discriminant > 0) {
        double x = (-b / 2 + sqrt(discriminant)) / 2;
        double y = sqrt(a + c - x * x);

        p1->x = (c1.center.x + c2.center.x) / 2 + x;
        p1->y = (c1.center.y + c2.center.y) / 2 + y;

        p2->x = (c1.center.x + c2.center.x) / 2 - x;
        p2->y = (c1.center.y + c2.center.y) / 2 - y;
    } else if (discriminant == 0) {
        double x = -b / 2;
        double y = sqrt(a + c - x * x);

        p1->x = c1.center.x + x;
        p1->y = c1.center.y + y;
        p2->x = p1->x;
        p2->y = p1->y;
    } else {
        // Circles do not intersect
        p1->x = NAN;
        p2->x = NAN;
    }
}

int main() {
    Circle circle1 = {{(1.0, 1.0), 2.0}, 1.0};
    Circle circle2 = {{(3.0, 3.0), 2.0}, 1.5};

    Point p1, p2;
    circles_intersect(circle1, circle2, &p1, &p2);

    if (!isnan(p1.x)) {
        printf("Circles intersect at (%lf, %lf)\n", p1.x, p1.y);
        printf("And also at (%lf, %lf)\n", p2.x, p2.y);
    } else {
        printf("Circles do not intersect\n");
    }

    return 0;
}