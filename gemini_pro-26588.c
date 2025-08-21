//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the structure of a point in 2D space
typedef struct {
    double x;
    double y;
} Point;

// Define the structure of a line segment in 2D space
typedef struct {
    Point p1;
    Point p2;
} LineSegment;

// Define the function to calculate the distance between two points
double distance(Point p1, Point p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

// Define the function to check if two line segments intersect
int intersect(LineSegment l1, LineSegment l2) {
    // Check if the two line segments are parallel
    if ((l1.p2.x - l1.p1.x) * (l2.p2.y - l2.p1.y) == (l2.p2.x - l2.p1.x) * (l1.p2.y - l1.p1.y)) {
        return 0;
    }
    
    // Calculate the intersection point of the two line segments
    double t1 = ((l2.p1.x - l1.p1.x) * (l2.p2.y - l1.p1.y) - (l2.p1.y - l1.p1.y) * (l2.p2.x - l1.p1.x)) / ((l1.p2.x - l1.p1.x) * (l2.p2.y - l2.p1.y) - (l2.p2.x - l2.p1.x) * (l1.p2.y - l1.p1.y));
    double t2 = ((l1.p1.x - l2.p1.x) * (l1.p2.y - l2.p1.y) - (l1.p1.y - l2.p1.y) * (l1.p2.x - l2.p1.x)) / ((l1.p2.x - l1.p1.x) * (l2.p2.y - l2.p1.y) - (l2.p2.x - l2.p1.x) * (l1.p2.y - l1.p1.y));
    
    // Check if the intersection point is on both line segments
    if (t1 >= 0 && t1 <= 1 && t2 >= 0 && t2 <= 1) {
        return 1;
    } else {
        return 0;
    }
}

// Define the function to calculate the area of a triangle given its three vertices
double triangleArea(Point p1, Point p2, Point p3) {
    return abs((p1.x * (p2.y - p3.y) + p2.x * (p3.y - p1.y) + p3.x * (p1.y - p2.y)) / 2);
}

// Define the function to check if a point is inside a triangle
int pointInTriangle(Point p, Point t1, Point t2, Point t3) {
    // Calculate the areas of the three sub-triangles formed by the point and the vertices of the triangle
    double a1 = triangleArea(p, t1, t2);
    double a2 = triangleArea(p, t2, t3);
    double a3 = triangleArea(p, t3, t1);
    
    // Check if the sum of the areas of the three sub-triangles is equal to the area of the triangle
    if (abs(a1 + a2 + a3 - triangleArea(t1, t2, t3)) < 1e-6) {
        return 1;
    } else {
        return 0;
    }
}

// Define the main function
int main() {
    // Define the vertices of the triangle
    Point t1 = {0, 0};
    Point t2 = {1, 0};
    Point t3 = {0, 1};
    
    // Define the point to be checked
    Point p = {0.5, 0.5};
    
    // Check if the point is inside the triangle
    if (pointInTriangle(p, t1, t2, t3)) {
        printf("The point is inside the triangle.\n");
    } else {
        printf("The point is outside the triangle.\n");
    }
    
    return 0;
}