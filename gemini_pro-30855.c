//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the data type for a point in 3D space
typedef struct {
    double x;
    double y;
    double z;
} Point3D;

// Define the data type for a triangle
typedef struct {
    Point3D p1;
    Point3D p2;
    Point3D p3;
} Triangle;

// Create a new point in 3D space
Point3D createPoint3D(double x, double y, double z) {
    Point3D point;
    point.x = x;
    point.y = y;
    point.z = z;
    return point;
}

// Create a new triangle
Triangle createTriangle(Point3D p1, Point3D p2, Point3D p3) {
    Triangle triangle;
    triangle.p1 = p1;
    triangle.p2 = p2;
    triangle.p3 = p3;
    return triangle;
}

// Calculate the area of a triangle
double calculateTriangleArea(Triangle triangle) {
    double a = sqrt(pow(triangle.p2.x - triangle.p1.x, 2) + pow(triangle.p2.y - triangle.p1.y, 2) + pow(triangle.p2.z - triangle.p1.z, 2));
    double b = sqrt(pow(triangle.p3.x - triangle.p2.x, 2) + pow(triangle.p3.y - triangle.p2.y, 2) + pow(triangle.p3.z - triangle.p2.z, 2));
    double c = sqrt(pow(triangle.p1.x - triangle.p3.x, 2) + pow(triangle.p1.y - triangle.p3.y, 2) + pow(triangle.p1.z - triangle.p3.z, 2));
    double s = (a + b + c) / 2;
    double area = sqrt(s * (s - a) * (s - b) * (s - c));
    return area;
}

// Print the details of a triangle
void printTriangle(Triangle triangle) {
    printf("Triangle:\n");
    printf("  Vertex 1: (%f, %f, %f)\n", triangle.p1.x, triangle.p1.y, triangle.p1.z);
    printf("  Vertex 2: (%f, %f, %f)\n", triangle.p2.x, triangle.p2.y, triangle.p2.z);
    printf("  Vertex 3: (%f, %f, %f)\n", triangle.p3.x, triangle.p3.y, triangle.p3.z);
    printf("  Area: %f\n", calculateTriangleArea(triangle));
}

// Generate a random point in 3D space
Point3D generateRandomPoint3D() {
    double x = (double)rand() / (double)RAND_MAX;
    double y = (double)rand() / (double)RAND_MAX;
    double z = (double)rand() / (double)RAND_MAX;
    return createPoint3D(x, y, z);
}

// Generate a random triangle
Triangle generateRandomTriangle() {
    Point3D p1 = generateRandomPoint3D();
    Point3D p2 = generateRandomPoint3D();
    Point3D p3 = generateRandomPoint3D();
    return createTriangle(p1, p2, p3);
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate a random triangle
    Triangle triangle = generateRandomTriangle();

    // Print the details of the triangle
    printTriangle(triangle);

    return 0;
}