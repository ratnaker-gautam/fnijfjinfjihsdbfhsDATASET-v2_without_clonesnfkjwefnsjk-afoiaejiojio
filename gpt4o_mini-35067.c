//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100

typedef struct {
    double x, y;
} Point;

typedef struct {
    Point points[MAX_POINTS];
    int numPoints;
} Polygon;

// Function prototypes
double calculateArea(Polygon* polygon);
double calculatePerimeter(Polygon* polygon);
int isPointInsidePolygon(Polygon* polygon, Point p);
void displayPolygon(Polygon* polygon);
double calculateDistance(Point a, Point b);
void inputPolygon(Polygon* polygon);

int main() {
    Polygon polygon;
    polygon.numPoints = 0;

    printf("Polygon Area and Perimeter Calculator\n");

    inputPolygon(&polygon);

    displayPolygon(&polygon);

    double area = calculateArea(&polygon);
    double perimeter = calculatePerimeter(&polygon);

    printf("Area: %.2f\n", area);
    printf("Perimeter: %.2f\n", perimeter);

    Point testPoint;
    printf("Enter a point (x y) to check if it's inside the polygon: ");
    scanf("%lf %lf", &testPoint.x, &testPoint.y);

    if (isPointInsidePolygon(&polygon, testPoint)) {
        printf("The point (%.2f, %.2f) is inside the polygon.\n", testPoint.x, testPoint.y);
    } else {
        printf("The point (%.2f, %.2f) is outside the polygon.\n", testPoint.x, testPoint.y);
    }

    return 0;
}

void inputPolygon(Polygon* polygon) {
    printf("Enter number of points in the polygon: ");
    scanf("%d", &polygon->numPoints);

    if (polygon->numPoints > MAX_POINTS || polygon->numPoints < 3) {
        printf("Invalid number of points! Please enter between 3 and %d.\n", MAX_POINTS);
        exit(1);
    }

    printf("Enter the points (x y) one by one:\n");
    for (int i = 0; i < polygon->numPoints; i++) {
        scanf("%lf %lf", &polygon->points[i].x, &polygon->points[i].y);
    }
}

double calculateArea(Polygon* polygon) {
    double area = 0.0;
    int j = polygon->numPoints - 1; // Last vertex is the 'previous' vertex to the first

    for (int i = 0; i < polygon->numPoints; i++) {
        area += (polygon->points[j].x + polygon->points[i].x) * (polygon->points[j].y - polygon->points[i].y);
        j = i; // j is previous vertex to i
    }
    return fabs(area) / 2.0;
}

double calculatePerimeter(Polygon* polygon) {
    double perimeter = 0.0;
    for (int i = 0; i < polygon->numPoints; i++) {
        perimeter += calculateDistance(polygon->points[i], polygon->points[(i + 1) % polygon->numPoints]);
    }
    return perimeter;
}

double calculateDistance(Point a, Point b) {
    return sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2));
}

int isPointInsidePolygon(Polygon* polygon, Point p) {
    int count = 0;
    for (int i = 0; i < polygon->numPoints; i++) {
        Point a = polygon->points[i];
        Point b = polygon->points[(i + 1) % polygon->numPoints];

        // Check if the point is on the border of the polygon
        if ((p.x - a.x) * (b.y - a.y) - (p.y - a.y) * (b.x - a.x) == 0 &&
            (p.x >= fmin(a.x, b.x) && p.x <= fmax(a.x, b.x)) &&
            (p.y >= fmin(a.y, b.y) && p.y <= fmax(a.y, b.y))) {
            return 1; // Point is on border
        }

        // Check if the ray from the point intersects with the side
        if ((p.y > a.y) != (p.y > b.y) &&
            (p.x < (b.x - a.x) * (p.y - a.y) / (b.y - a.y) + a.x)) {
            count++;
        }
    }
    return count % 2; // Point is inside if count of intersections is odd
}

void displayPolygon(Polygon* polygon) {
    printf("Polygon points:\n");
    for (int i = 0; i < polygon->numPoints; i++) {
        printf("Point %d: (%.2f, %.2f)\n", i + 1, polygon->points[i].x, polygon->points[i].y);
    }
}