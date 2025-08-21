//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100

typedef struct {
    double x, y;
} Point;

Point points[MAX_POINTS];
int pointCount = 0;

void addPoint(double x, double y) {
    if (pointCount < MAX_POINTS) {
        points[pointCount++] = (Point){x, y};
    } else {
        printf("Max points reached.\n");
    }
}

double distance(Point a, Point b) {
    return sqrt((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y));
}

double areaOfTriangle(Point a, Point b, Point c) {
    return fabs((a.x*(b.y-c.y) + b.x*(c.y-a.y) + c.x*(a.y-b.y)) / 2.0);
}

double polygonArea(Point *pts, int n) {
    if (n < 3) return 0.0;
    double area = 0.0;
    for (int i = 0; i < n; i++) {
        area += (pts[i].x * pts[(i + 1) % n].y) - (pts[i].y * pts[(i + 1) % n].x);
    }
    return fabs(area) / 2.0;
}

void sortPointsByAngle(Point origin) {
    Point temp;
    for (int i = 0; i < pointCount - 1; i++) {
        for (int j = 0; j < pointCount - i - 1; j++) {
            double angle1 = atan2(points[j].y - origin.y, points[j].x - origin.x);
            double angle2 = atan2(points[j + 1].y - origin.y, points[j + 1].x - origin.x);
            if (angle1 > angle2) {
                temp = points[j];
                points[j] = points[j + 1];
                points[j + 1] = temp;
            }
        }
    }
}

void convexHull() {
    if (pointCount < 3) {
        printf("Convex hull requires at least 3 points.\n");
        return;
    }
    int hull[MAX_POINTS];
    int hullSize = 0;

    // Finding the leftmost point
    Point origin = points[0];
    for (int i = 1; i < pointCount; i++) {
        if (points[i].x < origin.x) {
            origin = points[i];
        }
    }

    // Sorting points by angle with respect to the origin
    sortPointsByAngle(origin);

    // Using the gift wrapping algorithm
    int p = 0;
    do {
        hull[hullSize++] = p;
        int next = (p + 1) % pointCount;
        for (int i = 0; i < pointCount; i++) {
            if (i == p) continue;
            double cross = (points[next].x - points[p].x) * (points[i].y - points[p].y) -
                           (points[next].y - points[p].y) * (points[i].x - points[p].x);
            if (cross < 0) {
                next = i;
            }
        }
        p = next;
    } while (p != hull[0]);

    // Printing the convex hull
    printf("Convex Hull Points:\n");
    for (int i = 0; i < hullSize; i++) {
        printf("(%lf, %lf)\n", points[hull[i]].x, points[hull[i]].y);
    }
}

int main() {
    addPoint(1.0, 1.0);
    addPoint(2.0, 5.0);
    addPoint(3.0, 3.0);
    addPoint(5.0, 3.0);
    addPoint(3.0, 2.0);
    addPoint(3.0, 4.0);
    addPoint(5.0, 1.0);

    printf("Area of Polygon: %lf\n", polygonArea(points, pointCount));

    convexHull();

    return 0;
}