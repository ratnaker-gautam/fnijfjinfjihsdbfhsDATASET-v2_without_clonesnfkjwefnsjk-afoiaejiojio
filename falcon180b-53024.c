//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: careful
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#define PI 3.14159

// Struct to hold 2D point coordinates
typedef struct {
    double x;
    double y;
} Point;

// Function to calculate the distance between two points
double distance(Point p1, Point p2) {
    double dx = p2.x - p1.x;
    double dy = p2.y - p1.y;
    return sqrt(dx*dx + dy*dy);
}

// Function to calculate the midpoint between two points
Point midpoint(Point p1, Point p2) {
    double mx = (p1.x + p2.x) / 2;
    double my = (p1.y + p2.y) / 2;
    Point mid;
    mid.x = mx;
    mid.y = my;
    return mid;
}

// Function to calculate the area of a triangle given its three vertices
double triangle_area(Point p1, Point p2, Point p3) {
    Point a = midpoint(p1, p2);
    Point b = midpoint(p2, p3);
    Point c = midpoint(p3, p1);
    double area = 0.5 * distance(a, b) * distance(b, c) * sin(PI/3);
    return area;
}

// Main function
int main() {
    Point p1, p2, p3;
    p1.x = 0;
    p1.y = 0;
    p2.x = 3;
    p2.y = 4;
    p3.x = 6;
    p3.y = 0;
    double area = triangle_area(p1, p2, p3);
    printf("The area of the triangle is: %lf\n", area);
    return 0;
}