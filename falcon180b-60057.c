//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: Cryptic
#include <stdio.h>
#include <math.h>

// Function to calculate distance between two points
double distance(double x1, double y1, double x2, double y2) {
    return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
}

// Function to calculate intersection of two lines
void intersection(double x1, double y1, double x2, double y2, double x3, double y3, double x4, double y4, double *x, double *y) {
    double a1 = y2 - y1;
    double b1 = x1 - x2;
    double c1 = x1 * y2 - x2 * y1;

    double a2 = y4 - y3;
    double b2 = x3 - x4;
    double c2 = x3 * y4 - x4 * y3;

    double det = a1 * b2 - a2 * b1;

    if (det == 0) {
        // Lines are parallel, no intersection
        return;
    }

    double x_intersection = (b2 * c1 - b1 * c2) / det;
    double y_intersection = (a1 * c2 - a2 * c1) / det;

    *x = x_intersection;
    *y = y_intersection;
}

// Function to calculate area of a triangle
double triangle_area(double x1, double y1, double x2, double y2, double x3, double y3) {
    double a = distance(x1, y1, x2, y2);
    double b = distance(x2, y2, x3, y3);
    double c = distance(x3, y3, x1, y1);

    double s = (a + b + c) / 2;

    return sqrt(s * (s - a) * (s - b) * (s - c));
}

int main() {
    double x1 = 0, y1 = 0;
    double x2 = 3, y2 = 4;
    double x3 = 6, y3 = 0;
    double x4 = 9, y4 = 4;

    double x_intersection, y_intersection;
    intersection(x1, y1, x2, y2, x3, y3, x4, y4, &x_intersection, &y_intersection);

    printf("Intersection at (%f, %f)\n", x_intersection, y_intersection);

    double area = triangle_area(x1, y1, x2, y2, x_intersection, y_intersection);
    printf("Area of triangle: %f\n", area);

    return 0;
}