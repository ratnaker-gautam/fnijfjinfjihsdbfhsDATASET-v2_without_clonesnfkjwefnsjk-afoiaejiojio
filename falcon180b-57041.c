//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a point in 2D space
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
    return (Point) {mx, my};
}

// Function to calculate the area of a triangle given three points
double triangle_area(Point p1, Point p2, Point p3) {
    double d1 = distance(p1, p2);
    double d2 = distance(p2, p3);
    double d3 = distance(p3, p1);
    double s = (d1 + d2 + d3) / 2;
    return sqrt(s * (s - d1) * (s - d2) * (s - d3));
}

// Function to calculate the perimeter of a polygon given an array of points
double polygon_perimeter(Point* points, int n) {
    double perimeter = 0;
    for (int i = 0; i < n; i++) {
        Point p1 = points[i];
        Point p2 = points[(i+1)%n];
        perimeter += distance(p1, p2);
    }
    return perimeter;
}

// Function to calculate the area of a polygon given an array of points
double polygon_area(Point* points, int n) {
    double area = 0;
    for (int i = 0; i < n; i++) {
        Point p1 = points[i];
        Point p2 = points[(i+1)%n];
        Point p3 = points[(i+2)%n];
        area += triangle_area(p1, p2, p3);
    }
    return area;
}

int main() {
    Point points[5] = {(Point) {0, 0}, (Point) {1, 0}, (Point) {1, 1}, (Point) {0, 1}, (Point) {0, 0}};
    double perimeter = polygon_perimeter(points, 5);
    double area = polygon_area(points, 5);
    printf("Perimeter: %f\n", perimeter);
    printf("Area: %f\n", area);
    return 0;
}