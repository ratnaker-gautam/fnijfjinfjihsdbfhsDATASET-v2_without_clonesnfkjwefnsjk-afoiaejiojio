//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the structure of a point in 2D space
typedef struct {
    double x;
    double y;
} Point;

// Function to calculate the distance between two points
double distance(Point p1, Point p2) {
    return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
}

// Function to check if a point is inside a circle
int isInsideCircle(Point point, Point center, double radius) {
    return distance(point, center) <= radius;
}

// Function to calculate the area of a triangle
double triangleArea(Point p1, Point p2, Point p3) {
    double side1 = distance(p1, p2);
    double side2 = distance(p1, p3);
    double side3 = distance(p2, p3);
    double semiperimeter = (side1 + side2 + side3) / 2;
    return sqrt(semiperimeter * (semiperimeter - side1) * (semiperimeter - side2) * (semiperimeter - side3));
}

// Function to determine if a triangle is right angled
int isRightAngledTriangle(Point p1, Point p2, Point p3) {
    double side1 = distance(p1, p2);
    double side2 = distance(p1, p3);
    double side3 = distance(p2, p3);
    return (side1 * side1 + side2 * side2 == side3 * side3) ||
           (side1 * side1 + side3 * side3 == side2 * side2) ||
           (side2 * side2 + side3 * side3 == side1 * side1);
}

// Function to test the geometric algorithms
int main() {
    // Create three points in 2D space
    Point p1 = {0, 0};
    Point p2 = {4, 0};
    Point p3 = {0, 3};

    // Calculate the distance between the points
    printf("Distance between p1 and p2: %.2f\n", distance(p1, p2));
    printf("Distance between p1 and p3: %.2f\n", distance(p1, p3));

    // Check if p3 is inside a circle with center p1 and radius 2
    printf("Is p3 inside the circle? %s\n", isInsideCircle(p3, p1, 2) ? "Yes" : "No");

    // Calculate the area of the triangle formed by p1, p2, and p3
    printf("Area of the triangle: %.2f\n", triangleArea(p1, p2, p3));

    // Check if the triangle is right-angled
    printf("Is the triangle right-angled? %s\n", isRightAngledTriangle(p1, p2, p3) ? "Yes" : "No");

    return 0;
}