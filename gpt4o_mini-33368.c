//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define MAX_POINTS 1000

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point points[MAX_POINTS];
    int size;
} Polygon;

// Function to calculate the area of a polygon using the Shoelace formula
double calculatePolygonArea(Polygon *polygon) {
    double area = 0.0;
    
    for (int i = 0; i < polygon->size; i++) {
        int j = (i + 1) % polygon->size; // Next vertex index
        area += (polygon->points[i].x * polygon->points[j].y) - (polygon->points[j].x * polygon->points[i].y);
    }
    
    return fabs(area) / 2.0;
}

// Function to check if a point is inside a polygon using ray-casting algorithm
int isPointInPolygon(Point p, Polygon *polygon) {
    int intersects = 0;
    
    for (int i = 0; i < polygon->size; i++) {
        Point p1 = polygon->points[i];
        Point p2 = polygon->points[(i + 1) % polygon->size];
        
        // Check if the line segment between p1 and p2 intersects with ray from p to the right
        if ((p1.y > p.y) != (p2.y > p.y) &&
            (p.x < (p2.x - p1.x) * (p.y - p1.y) / (p2.y - p1.y) + p1.x)) {
            intersects = !intersects; // Toggle the intersection count
        }
    }
    
    return intersects;
}

// Function to display the polygon
void displayPolygon(Polygon *polygon) {
    printf("Polygon Points:\n");
    for (int i = 0; i < polygon->size; i++) {
        printf("Point %d: (%.2f, %.2f)\n", i + 1, polygon->points[i].x, polygon->points[i].y);
    }
}

// Function to generate a random polygon
void generateRandomPolygon(Polygon *polygon, int numVertices) {
    polygon->size = numVertices;
    
    for (int i = 0; i < numVertices; i++) {
        polygon->points[i].x = rand() % 100; // Random x-coordinate
        polygon->points[i].y = rand() % 100; // Random y-coordinate
    }
}

// Function to check if the polygon is convex
int isConvexPolygon(Polygon *polygon) {
    int sign = 0;
    
    for (int i = 0; i < polygon->size; i++) {
        double dx1 = polygon->points[(i + 2) % polygon->size].x - polygon->points[(i + 1) % polygon->size].x;
        double dy1 = polygon->points[(i + 2) % polygon->size].y - polygon->points[(i + 1) % polygon->size].y;
        double dx2 = polygon->points[i].x - polygon->points[(i + 1) % polygon->size].x;
        double dy2 = polygon->points[i].y - polygon->points[(i + 1) % polygon->size].y;
        
        double crossProduct = dx1 * dy2 - dy1 * dx2;
        
        if (crossProduct != 0) {
            if (sign == 0) {
                sign = (crossProduct > 0) ? 1 : -1;
            } else if ((crossProduct > 0) != (sign > 0)) {
                return 0; // Not convex
            }
        }
    }
    
    return 1; // Convex polygon
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    
    int numVertices = 5; // Number of vertices for the polygon
    Polygon polygon;
    
    generateRandomPolygon(&polygon, numVertices);
    displayPolygon(&polygon);
    
    double area = calculatePolygonArea(&polygon);
    printf("Area of the polygon: %.2f\n", area);
    
    Point testPoint = {30, 30}; // Example point for inclusion test
    int inside = isPointInPolygon(testPoint, &polygon);
    
    if (inside) {
        printf("Point (%.2f, %.2f) is inside the polygon.\n", testPoint.x, testPoint.y);
    } else {
        printf("Point (%.2f, %.2f) is outside the polygon.\n", testPoint.x, testPoint.y);
    }
    
    if (isConvexPolygon(&polygon)) {
        printf("The polygon is convex.\n");
    } else {
        printf("The polygon is not convex.\n");
    }

    return 0;
}