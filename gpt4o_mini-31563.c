//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100

typedef struct {
    double x, y;
} Point;

typedef struct {
    Point p1, p2;
} LineSegment;

int compare(const void *a, const void *b) {
    Point *p1 = (Point *)a;
    Point *p2 = (Point *)b;
    return (p1->x > p2->x) - (p1->x < p2->x);
}

double distance(Point p1, Point p2) {
    return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
}

double areaOfTriangle(Point a, Point b, Point c) {
    return fabs((a.x * (b.y - c.y) + b.x * (c.y - a.y) + c.x * (a.y - b.y)) / 2.0);
}

int isPointInTriangle(Point pt, Point v1, Point v2, Point v3) {
    double A = areaOfTriangle(v1, v2, v3);
    double A1 = areaOfTriangle(pt, v2, v3);
    double A2 = areaOfTriangle(v1, pt, v3);
    double A3 = areaOfTriangle(v1, v2, pt);
    return (A1 + A2 + A3 <= A);
}

void printPoint(Point p) {
    printf("Point: (%.2f, %.2f)\n", p.x, p.y);
}

LineSegment readLineSegment() {
    LineSegment segment;
    printf("Enter coordinates for Point 1 (x1 y1): ");
    scanf("%lf %lf", &segment.p1.x, &segment.p1.y);
    printf("Enter coordinates for Point 2 (x2 y2): ");
    scanf("%lf %lf", &segment.p2.x, &segment.p2.y);
    return segment;
}

void readPoints(Point points[], int count) {
    for (int i = 0; i < count; i++) {
        printf("Enter coordinates for Point %d (x y): ", i + 1);
        scanf("%lf %lf", &points[i].x, &points[i].y);
    }
}

void findPointsInLineSegment(Point points[], int numPoints, LineSegment segment) {
    printf("Points within the line segment:\n");
    for (int i = 0; i < numPoints; i++) {
        double d1 = distance(segment.p1, points[i]);
        double d2 = distance(segment.p2, points[i]);
        double lineLength = distance(segment.p1, segment.p2);
        if (fabs((d1 + d2) - lineLength) < 1e-6) { // accounting for precision
            printPoint(points[i]);
        }
    }
}

void generateConvexHull(Point points[], int numPoints) {
    if (numPoints < 3) {
        printf("Convex hull is not possible with less than 3 points.\n");
        return;
    }

    Point hull[MAX_POINTS];
    int hullSize = 0;

    qsort(points, numPoints, sizeof(Point), compare);

    for (int i = 0; i < numPoints; i++) {
        while (hullSize >= 2 && 
               (hull[hullSize - 2].x * (hull[hullSize - 1].y - points[i].y) + 
                hull[hullSize - 1].x * (points[i].y - hull[hullSize - 2].y) + 
                points[i].x * (hull[hullSize - 2].y - hull[hullSize - 1].y)) <= 0) {
            hullSize--;
        }
        hull[hullSize++] = points[i];
    }

    int t = hullSize + 1;
    for (int i = numPoints - 2; i >= 0; i--) {
        while (hullSize >= t && 
               (hull[hullSize - 2].x * (hull[hullSize - 1].y - points[i].y) + 
                hull[hullSize - 1].x * (points[i].y - hull[hullSize - 2].y) + 
                points[i].x * (hull[hullSize - 2].y - hull[hullSize - 1].y)) <= 0) {
            hullSize--;
        }
        hull[hullSize++] = points[i];
    }

    printf("Convex Hull points:\n");
    for (int i = 0; i < hullSize - 1; i++) { // last point is same as first
        printPoint(hull[i]);
    }
}

int main() {
    Point points[MAX_POINTS];
    int numPoints;
    LineSegment segment;

    printf("Enter the number of points: ");
    scanf("%d", &numPoints);
    
    if (numPoints > MAX_POINTS) {
        printf("Maximum allowed is %d points.\n", MAX_POINTS);
        return 1;
    }

    readPoints(points, numPoints);
    segment = readLineSegment();
    
    findPointsInLineSegment(points, numPoints, segment);
    generateConvexHull(points, numPoints);

    return 0;
}