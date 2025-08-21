//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: realistic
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
} PointSet;

// Function prototypes
void addPoint(PointSet *set, double x, double y);
void printPoints(const PointSet *set);
double calculateDistance(Point a, Point b);
void findConvexHull(PointSet *set, PointSet *hull);
void drawPolygon(PointSet *hull);

int main() {
    PointSet pointSet;
    pointSet.size = 0;

    // Adding some random points
    addPoint(&pointSet, 0.0, 0.0);
    addPoint(&pointSet, 1.0, 1.0);
    addPoint(&pointSet, 2.0, 0.5);
    addPoint(&pointSet, 3.0, 3.0);
    addPoint(&pointSet, 4.0, 1.5);
    addPoint(&pointSet, 3.0, 1.0);
    addPoint(&pointSet, 0.5, 2.0);
    addPoint(&pointSet, 2.0, 3.0);
    addPoint(&pointSet, 2.5, 2.5);
    
    printf("Points added:\n");
    printPoints(&pointSet);

    PointSet hull;
    hull.size = 0;

    findConvexHull(&pointSet, &hull);

    printf("\nConvex Hull points:\n");
    printPoints(&hull);

    drawPolygon(&hull);

    return 0;
}

void addPoint(PointSet *set, double x, double y) {
    if (set->size < MAX_POINTS) {
        set->points[set->size].x = x;
        set->points[set->size].y = y;
        set->size++;
    } else {
        printf("PointSet is full!\n");
    }
}

void printPoints(const PointSet *set) {
    for (int i = 0; i < set->size; i++) {
        printf("Point %d: (%.2f, %.2f)\n", i + 1, set->points[i].x, set->points[i].y);
    }
}

double calculateDistance(Point a, Point b) {
    return sqrt((b.x - a.x) * (b.x - a.x) + (b.y - a.y) * (b.y - a.y));
}

int orientation(Point p, Point q, Point r) {
    double val = (q.y - p.y) * (r.x - q.x) - (q.x - p.x) * (r.y - q.y);
    
    if (val == 0) return 0;  // Collinear
    return (val > 0) ? 1 : 2; // Clockwise or Counterclockwise
}

void findConvexHull(PointSet *set, PointSet *hull) {
    int l = 0;
    for (int i = 1; i < set->size; i++)
        if (set->points[i].x < set->points[l].x)
            l = i;

    int p = l, q;
    do {
        hull->points[hull->size++] = set->points[p];
        q = (p + 1) % set->size;

        for (int i = 0; i < set->size; i++) {
            if (orientation(set->points[p], set->points[i], set->points[q]) == 2)
                q = i;
        }

        p = q;

    } while (p != l);
}

void drawPolygon(PointSet *hull) {
    printf("\nDrawing Convex Hull Polygon:\n");
    for (int i = 0; i < hull->size; i++) {
        printf("Line from (%.2f, %.2f) to (%.2f, %.2f)\n", hull->points[i].x, hull->points[i].y,
               hull->points[(i + 1) % hull->size].x, hull->points[(i + 1) % hull->size].y);
    }
}