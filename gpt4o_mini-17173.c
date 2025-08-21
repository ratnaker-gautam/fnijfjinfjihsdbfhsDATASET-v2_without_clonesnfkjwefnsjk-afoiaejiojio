//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point points[MAX_POINTS];
    int count;
} Polygon;

// Function prototypes
Polygon* createPolygon();
void freePolygon(Polygon* polygon);
int addPoint(Polygon* polygon, double x, double y);
void printPolygon(const Polygon* polygon);
double polygonArea(const Polygon* polygon);
int isPointInsidePolygon(const Polygon* polygon, Point p);
double calculateDistance(Point a, Point b);
void computeConvexHull(Polygon* polygon);
void swap(Point* a, Point* b);
int compare(const void* a, const void* b);
double crossProduct(Point a, Point b, Point c);

// Entry Point
int main() {
    Polygon* polygon = createPolygon();
    if (!polygon) {
        fprintf(stderr, "Error allocating memory for polygon!\n");
        return EXIT_FAILURE;
    }

    // Adding points to the polygon
    addPoint(polygon, 0, 0);
    addPoint(polygon, 4, 0);
    addPoint(polygon, 4, 4);
    addPoint(polygon, 0, 4);
    addPoint(polygon, 2, 2);

    printf("Polygon Points:\n");
    printPolygon(polygon);

    printf("Area of polygon: %.2f\n", polygonArea(polygon));

    Point testPoint = {2, 2};
    if (isPointInsidePolygon(polygon, testPoint)) {
        printf("Point (%.1f, %.1f) is inside the polygon.\n", testPoint.x, testPoint.y);
    } else {
        printf("Point (%.1f, %.1f) is outside the polygon.\n", testPoint.x, testPoint.y);
    }

    computeConvexHull(polygon);
    printf("Convex Hull Points:\n");
    printPolygon(polygon);

    freePolygon(polygon);
    return EXIT_SUCCESS;
}

Polygon* createPolygon() {
    Polygon* polygon = (Polygon*)malloc(sizeof(Polygon));
    if (!polygon) return NULL;
    polygon->count = 0;
    return polygon;
}

void freePolygon(Polygon* polygon) {
    free(polygon);
}

int addPoint(Polygon* polygon, double x, double y) {
    if (polygon->count >= MAX_POINTS) return 0; // Cannot add more points
    polygon->points[polygon->count].x = x;
    polygon->points[polygon->count].y = y;
    polygon->count++;
    return 1; // Successful addition
}

void printPolygon(const Polygon* polygon) {
    for (int i = 0; i < polygon->count; i++) {
        printf("Point %d: (%.2f, %.2f)\n", i, polygon->points[i].x, polygon->points[i].y);
    }
}

double polygonArea(const Polygon* polygon) {
    double area = 0.0;
    for (int i = 0; i < polygon->count; i++) {
        int j = (i + 1) % polygon->count;
        area += polygon->points[i].x * polygon->points[j].y;
        area -= polygon->points[j].x * polygon->points[i].y;
    }
    return fabs(area) / 2.0;
}

double calculateDistance(Point a, Point b) {
    return sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2));
}

int isPointInsidePolygon(const Polygon* polygon, Point p) {
    int i, j, isInside = 0;
    for (i = 0, j = polygon->count - 1; i < polygon->count; j = i++) {
        if ((polygon->points[i].y > p.y) != (polygon->points[j].y > p.y) &&
            (p.x < (polygon->points[j].x - polygon->points[i].x) * (p.y - polygon->points[i].y) / (polygon->points[j].y - polygon->points[i].y) + polygon->points[i].x)) {
            isInside = !isInside;
        }
    }
    return isInside;
}

void computeConvexHull(Polygon* polygon) {
    if (polygon->count < 3) return;

    Point hull[MAX_POINTS];
    int hullCount = 0;

    // Sort points lexicographically
    qsort(polygon->points, polygon->count, sizeof(Point), compare);

    // Build lower hull
    for (int i = 0; i < polygon->count; ++i) {
        while (hullCount >= 2 && crossProduct(hull[hullCount - 2], hull[hullCount - 1], polygon->points[i]) <= 0) {
            hullCount--;
        }
        hull[hullCount++] = polygon->points[i];
    }

    // Build upper hull
    int lowerHullCount = hullCount;
    for (int i = polygon->count - 1; i >= 0; --i) {
        while (hullCount > lowerHullCount && crossProduct(hull[hullCount - 2], hull[hullCount - 1], polygon->points[i]) <= 0) {
            hullCount--;
        }
        hull[hullCount++] = polygon->points[i];
    }

    hullCount--; // Remove the last point because it's the same as the first one
    polygon->count = hullCount;
    for (int i = 0; i < hullCount; i++) {
        polygon->points[i] = hull[i];
    }
}

int compare(const void* a, const void* b) {
    const Point* pointA = (const Point*)a;
    const Point* pointB = (const Point*)b;
    if (pointA->x < pointB->x) return -1;
    if (pointA->x > pointB->x) return 1;
    if (pointA->y < pointB->y) return -1;
    if (pointA->y > pointB->y) return 1;
    return 0; // Equal points
}

double crossProduct(Point a, Point b, Point c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}