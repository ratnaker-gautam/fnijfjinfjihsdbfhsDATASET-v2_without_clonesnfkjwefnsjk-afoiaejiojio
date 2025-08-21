//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a structure for a point in 2D space
typedef struct {
    double x;
    double y;
} Point;

// Define a function to calculate the distance between two points
double distance(Point p1, Point p2) {
    double dx = p1.x - p2.x;
    double dy = p1.y - p2.y;
    return sqrt(dx*dx + dy*dy);
}

// Define a function to calculate the area of a triangle
double triangle_area(Point a, Point b, Point c) {
    double ab = distance(a, b);
    double ac = distance(a, c);
    double bc = distance(b, c);

    // Using Heron's formula
    double s = (ab + ac + bc) / 2;
    return sqrt(s * (s - ab) * (s - ac) * (s - bc));
}

// Define a function to calculate the perimeter of a triangle
double triangle_perimeter(Point a, Point b, Point c) {
    double ab = distance(a, b);
    double ac = distance(a, c);
    double bc = distance(b, c);

    return ab + ac + bc;
}

// Define a function to calculate the centroid of a triangle
Point triangle_centroid(Point a, Point b, Point c) {
    double ax = a.x;
    double ay = a.y;
    double bx = b.x;
    double by = b.y;
    double cx = c.x;
    double cy = c.y;

    double mx = (ax + bx + cx) / 3;
    double my = (ay + by + cy) / 3;

    Point centroid;
    centroid.x = mx;
    centroid.y = my;

    return centroid;
}

int main() {
    // Define three points to form a triangle
    Point a;
    a.x = 0;
    a.y = 0;

    Point b;
    b.x = 3;
    b.y = 4;

    Point c;
    c.x = 6;
    c.y = 0;

    // Calculate the area, perimeter and centroid of the triangle
    double area = triangle_area(a, b, c);
    double perimeter = triangle_perimeter(a, b, c);
    Point centroid = triangle_centroid(a, b, c);

    // Print the results
    printf("The area of the triangle is: %lf\n", area);
    printf("The perimeter of the triangle is: %lf\n", perimeter);
    printf("The centroid of the triangle is: (%lf, %lf)\n", centroid.x, centroid.y);

    return 0;
}