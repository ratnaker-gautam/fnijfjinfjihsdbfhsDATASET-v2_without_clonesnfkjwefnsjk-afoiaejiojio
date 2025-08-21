//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a point in 2D space
typedef struct {
    double x;
    double y;
} Point;

// Define a triangle in 2D space
typedef struct {
    Point a;
    Point b;
    Point c;
} Triangle;

// Define a function to calculate the area of a triangle
double triangle_area(Triangle t) {
    double area = 0.0;
    double ab = sqrt(pow(t.a.x - t.b.x, 2) + pow(t.a.y - t.b.y, 2));
    double bc = sqrt(pow(t.b.x - t.c.x, 2) + pow(t.b.y - t.c.y, 2));
    double ca = sqrt(pow(t.c.x - t.a.x, 2) + pow(t.c.y - t.a.y, 2));

    // Calculate semi-perimeter
    double s = (ab + bc + ca) / 2.0;

    // Calculate area using Heron's formula
    area = sqrt(s * (s - ab) * (s - bc) * (s - ca));

    return area;
}

// Define a function to calculate the perimeter of a triangle
double triangle_perimeter(Triangle t) {
    double perimeter = 0.0;
    perimeter += sqrt(pow(t.a.x - t.b.x, 2) + pow(t.a.y - t.b.y, 2));
    perimeter += sqrt(pow(t.b.x - t.c.x, 2) + pow(t.b.y - t.c.y, 2));
    perimeter += sqrt(pow(t.c.x - t.a.x, 2) + pow(t.c.y - t.a.y, 2));

    return perimeter;
}

// Define a function to calculate the centroid of a triangle
Point triangle_centroid(Triangle t) {
    double x = (t.a.x + t.b.x + t.c.x) / 3.0;
    double y = (t.a.y + t.b.y + t.c.y) / 3.0;

    Point centroid;
    centroid.x = x;
    centroid.y = y;

    return centroid;
}

int main() {
    // Define three points to create a triangle
    Point p1 = {0.0, 0.0};
    Point p2 = {3.0, 4.0};
    Point p3 = {6.0, 0.0};

    // Create a triangle using the three points
    Triangle t = {p1, p2, p3};

    // Calculate the area of the triangle
    double area = triangle_area(t);

    // Calculate the perimeter of the triangle
    double perimeter = triangle_perimeter(t);

    // Calculate the centroid of the triangle
    Point centroid = triangle_centroid(t);

    // Print the results
    printf("Area of the triangle: %.2lf\n", area);
    printf("Perimeter of the triangle: %.2lf\n", perimeter);
    printf("Centroid of the triangle: (%lf, %lf)\n", centroid.x, centroid.y);

    return 0;
}