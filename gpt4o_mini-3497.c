//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: systematic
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
    int size;
} PointCloud;

void addPoint(PointCloud* pc, double x, double y) {
    if (pc->size < MAX_POINTS) {
        pc->points[pc->size].x = x;
        pc->points[pc->size].y = y;
        pc->size++;
    } else {
        printf("Point cloud is full!\n");
    }
}

double calculateDistance(Point p1, Point p2) {
    return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
}

double calculatePerimeter(PointCloud* pc) {
    if (pc->size < 3) {
        printf("Not enough points to form a polygon!\n");
        return 0;
    }
    double perimeter = 0.0;
    for (int i = 0; i < pc->size; i++) {
        perimeter += calculateDistance(pc->points[i], pc->points[(i + 1) % pc->size]);
    }
    return perimeter;
}

void printPoints(PointCloud* pc) {
    for (int i = 0; i < pc->size; i++) {
        printf("Point %d: (%.2f, %.2f)\n", i+1, pc->points[i].x, pc->points[i].y);
    }
}

int orientation(Point p, Point q, Point r) {
    double val = (q.y - p.y) * (r.x - q.x) - (q.x - p.x) * (r.y - q.y);
    if (val == 0) return 0;  // collinear
    return (val > 0) ? 1 : 2; // clock or counter clock wise
}

void convexHull(PointCloud* pc) {
    if (pc->size < 3) {
        printf("Convex hull not possible with less than 3 points!\n");
        return;
    }

    Point hull[MAX_POINTS];
    int hullIndex = 0;

    // Find the leftmost point
    int leftmost = 0;
    for (int i = 1; i < pc->size; i++) {
        if (pc->points[i].x < pc->points[leftmost].x) {
            leftmost = i;
        }
    }

    int p = leftmost;
    do {
        hull[hullIndex++] = pc->points[p];
        int q = (p + 1) % pc->size;

        for (int i = 0; i < pc->size; i++) {
            if (orientation(pc->points[p], pc->points[q], pc->points[i]) == 2) {
                q = i; // More counterclockwise than current q
            }
        }
        p = q;

    } while (p != leftmost);

    printf("Convex Hull Points:\n");
    for (int i = 0; i < hullIndex; i++) {
        printf("Point %d: (%.2f, %.2f)\n", i+1, hull[i].x, hull[i].y);
    }
}

int main() {
    PointCloud pc;
    pc.size = 0;

    // Sample points
    addPoint(&pc, 0, 0);
    addPoint(&pc, 1, 1);
    addPoint(&pc, 2, 0);
    addPoint(&pc, 2, 2);
    addPoint(&pc, 0, 2);
    addPoint(&pc, 1, 0);
    addPoint(&pc, 0.5, 1);
    
    printPoints(&pc);
    printf("Perimeter of the polygon: %.2f\n", calculatePerimeter(&pc));

    convexHull(&pc);

    return 0;
}