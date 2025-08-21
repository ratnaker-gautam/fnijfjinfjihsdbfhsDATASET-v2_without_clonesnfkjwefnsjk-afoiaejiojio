//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x;
    double y;
} point;

typedef struct {
    point center;
    double radius;
} circle;

// Function to calculate the distance between two points
double distance(point p1, point p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

// Function to check if a point is inside a circle
int point_in_circle(point p, circle c) {
    return distance(p, c.center) <= c.radius;
}

// Function to calculate the area of a circle
double area_of_circle(circle c) {
    return PI * pow(c.radius, 2);
}

// Function to calculate the circumference of a circle
double circumference_of_circle(circle c) {
    return 2 * PI * c.radius;
}

int main() {
    // Create a circle
    circle c;
    c.center.x = 0;
    c.center.y = 0;
    c.radius = 5;

    // Create a point
    point p;
    p.x = 3;
    p.y = 4;

    // Check if the point is inside the circle
    int is_in_circle = point_in_circle(p, c);

    // Calculate the area of the circle
    double area = area_of_circle(c);

    // Calculate the circumference of the circle
    double circumference = circumference_of_circle(c);

    // Print the results
    printf("Is the point inside the circle? %s\n", is_in_circle ? "Yes" : "No");
    printf("Area of the circle: %f\n", area);
    printf("Circumference of the circle: %f\n", circumference);

    return 0;
}