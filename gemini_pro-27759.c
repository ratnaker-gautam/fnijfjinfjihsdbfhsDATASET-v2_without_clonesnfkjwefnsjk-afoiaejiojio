//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the point structure
typedef struct {
    double x;
    double y;
    double z;
} Point;

// Define the line structure
typedef struct {
    Point p1;
    Point p2;
} Line;

// Define the plane structure
typedef struct {
    Point p1;
    Point p2;
    Point p3;
} Plane;

// Define the sphere structure
typedef struct {
    Point center;
    double radius;
} Sphere;

// Function to create a point
Point create_point(double x, double y, double z) {
    Point p;
    p.x = x;
    p.y = y;
    p.z = z;
    return p;
}

// Function to create a line
Line create_line(Point p1, Point p2) {
    Line l;
    l.p1 = p1;
    l.p2 = p2;
    return l;
}

// Function to create a plane
Plane create_plane(Point p1, Point p2, Point p3) {
    Plane plane;
    plane.p1 = p1;
    plane.p2 = p2;
    plane.p3 = p3;
    return plane;
}

// Function to create a sphere
Sphere create_sphere(Point center, double radius) {
    Sphere sphere;
    sphere.center = center;
    sphere.radius = radius;
    return sphere;
}

// Function to print a point
void print_point(Point p) {
    printf("(%f, %f, %f)\n", p.x, p.y, p.z);
}

// Function to print a line
void print_line(Line l) {
    printf("Line from ");
    print_point(l.p1);
    printf(" to ");
    print_point(l.p2);
    printf("\n");
}

// Function to print a plane
void print_plane(Plane plane) {
    printf("Plane defined by points ");
    print_point(plane.p1);
    printf(", ");
    print_point(plane.p2);
    printf(", and ");
    print_point(plane.p3);
    printf("\n");
}

// Function to print a sphere
void print_sphere(Sphere sphere) {
    printf("Sphere with center ");
    print_point(sphere.center);
    printf(" and radius %f\n", sphere.radius);
}

// Main function
int main() {
    // Create a point
    Point p1 = create_point(1, 2, 3);

    // Create a line
    Line l1 = create_line(p1, create_point(4, 5, 6));

    // Create a plane
    Plane plane1 = create_plane(p1, create_point(7, 8, 9), create_point(10, 11, 12));

    // Create a sphere
    Sphere sphere1 = create_sphere(p1, 5);

    // Print the point
    printf("Point: ");
    print_point(p1);

    // Print the line
    printf("Line: ");
    print_line(l1);

    // Print the plane
    printf("Plane: ");
    print_plane(plane1);

    // Print the sphere
    printf("Sphere: ");
    print_sphere(sphere1);

    return 0;
}