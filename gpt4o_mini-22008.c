//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: calm
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define MAX_POINTS 1000

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point points[MAX_POINTS];
    int count;
} Polygon;

// Function to calculate the area of a polygon using the Shoelace theorem
double calculateArea(Polygon* poly) {
    double area = 0.0;
    int n = poly->count;

    for (int i = 0; i < n; i++) {
        double x1 = poly->points[i].x;
        double y1 = poly->points[i].y;
        double x2 = poly->points[(i + 1) % n].x; // Next vertex
        double y2 = poly->points[(i + 1) % n].y;

        area += (x1 * y2) - (x2 * y1);
    }
    area = fabs(area) / 2.0;
    return area;
}

// Function to check if point is inside polygon using the ray-casting algorithm
int isPointInsidePolygon(Point p, Polygon* poly) {
    int count = 0;
    int n = poly->count;

    for (int i = 0; i < n; i++) {
        Point v1 = poly->points[i];
        Point v2 = poly->points[(i + 1) % n];

        if (((v1.y > p.y) != (v2.y > p.y)) &&
            (p.x < (v2.x - v1.x) * (p.y - v1.y) / (v2.y - v1.y) + v1.x)) {
            count++;
        }
    }
    return count % 2; // true if inside
}

// Function to print the polygon coordinates
void printPolygon(Polygon* poly) {
    printf("Polygon vertices:\n");
    for (int i = 0; i < poly->count; i++) {
        printf("Vertex %d: (%.2f, %.2f)\n", i + 1, poly->points[i].x, poly->points[i].y);
    }
}

int main() {
    Polygon poly;
    poly.count = 5; // Define a pentagon for this example

    // Define the vertices of the pentagon
    poly.points[0] = (Point){0.0, 0.0};
    poly.points[1] = (Point){4.0, 0.0};
    poly.points[2] = (Point){5.0, 2.0};
    poly.points[3] = (Point){2.0, 5.0};
    poly.points[4] = (Point){0.0, 3.0};

    // Print vertices
    printPolygon(&poly);

    // Calculate area
    double area = calculateArea(&poly);
    printf("Area of the polygon: %.2f\n", area);

    // Test a point for being inside the polygon
    Point testPoint = {2.0, 1.0};
    if (isPointInsidePolygon(testPoint, &poly)) {
        printf("Point (%.2f, %.2f) is inside the polygon.\n", testPoint.x, testPoint.y);
    } else {
        printf("Point (%.2f, %.2f) is outside the polygon.\n", testPoint.x, testPoint.y);
    }

    // Test another point for being inside the polygon
    testPoint = (Point){6.0, 1.0};
    if (isPointInsidePolygon(testPoint, &poly)) {
        printf("Point (%.2f, %.2f) is inside the polygon.\n", testPoint.x, testPoint.y);
    } else {
        printf("Point (%.2f, %.2f) is outside the polygon.\n", testPoint.x, testPoint.y);
    }

    return 0;
}