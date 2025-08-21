//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a structure to represent a Point
typedef struct {
    double x;
    double y;
} Point;

// Define a structure to represent a Triangle
typedef struct {
    Point p1;
    Point p2;
    Point p3;
} Triangle;

// Function to calculate the area of a triangle using the shoelace formula
double calculateArea(Triangle triangle) {
    return fabs((triangle.p1.x * (triangle.p2.y - triangle.p3.y) +
                  triangle.p2.x * (triangle.p3.y - triangle.p1.y) +
                  triangle.p3.x * (triangle.p1.y - triangle.p2.y)) / 2.0);
}

// Function to check if a point lies inside a triangle
int isPointInTriangle(Triangle triangle, Point point) {
    double triangleArea = calculateArea(triangle);
    Triangle subTriangle1 = {triangle.p1, triangle.p2, point};
    Triangle subTriangle2 = {triangle.p2, triangle.p3, point};
    Triangle subTriangle3 = {triangle.p3, triangle.p1, point};
    
    double area1 = calculateArea(subTriangle1);
    double area2 = calculateArea(subTriangle2);
    double area3 = calculateArea(subTriangle3);

    return fabs(triangleArea - (area1 + area2 + area3)) < 1e-9;
}

// Function to create a random point within a given range
Point generateRandomPoint(double minX, double maxX, double minY, double maxY) {
    Point point;
    point.x = minX + (double)rand() / RAND_MAX * (maxX - minX);
    point.y = minY + (double)rand() / RAND_MAX * (maxY - minY);
    return point;
}

// Function to generate a random triangle
Triangle generateRandomTriangle(double minX, double maxX, double minY, double maxY) {
    Triangle triangle;
    triangle.p1 = generateRandomPoint(minX, maxX, minY, maxY);
    triangle.p2 = generateRandomPoint(minX, maxX, minY, maxY);
    triangle.p3 = generateRandomPoint(minX, maxX, minY, maxY);
    return triangle;
}

// Function to run the simulation
void runSimulation(int numPoints, int numTriangles, double minX, double maxX, double minY, double maxY) {
    int pointsInsideCount = 0;

    // Create random triangles
    Triangle triangles[numTriangles];
    for (int i = 0; i < numTriangles; i++) {
        triangles[i] = generateRandomTriangle(minX, maxX, minY, maxY);
    }

    // Generate random points and check if they are inside any triangle
    for (int i = 0; i < numPoints; i++) {
        Point point = generateRandomPoint(minX, maxX, minY, maxY);
        for (int j = 0; j < numTriangles; j++) {
            if (isPointInTriangle(triangles[j], point)) {
                pointsInsideCount++;
                break; // Count the point only once
            }
        }
    }

    // Display results
    printf("Total points generated: %d\n", numPoints);
    printf("Points inside triangles: %d\n", pointsInsideCount);
    printf("Percentage of points inside triangles: %.2f%%\n", 
           (double)pointsInsideCount / numPoints * 100);
}

int main() {
    int numPoints = 1000;
    int numTriangles = 10;
    double minX = 0.0, maxX = 100.0, minY = 0.0, maxY = 100.0;

    // Seed the random number generator
    srand(time(NULL));

    // Run the simulation
    runSimulation(numPoints, numTriangles, minX, maxX, minY, maxY);

    return 0;
}