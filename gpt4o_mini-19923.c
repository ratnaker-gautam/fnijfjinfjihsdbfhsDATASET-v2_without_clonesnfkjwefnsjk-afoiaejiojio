//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: Alan Turing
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
} PointSet;

void addPoint(PointSet* set, double x, double y) {
    if (set->count < MAX_POINTS) {
        set->points[set->count].x = x;
        set->points[set->count].y = y;
        set->count++;
    } else {
        printf("PointSet is full! Cannot add more points.\n");
    }
}

double distance(Point a, Point b) {
    return sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2));
}

double perimeter(PointSet* set) {
    double peri = 0.0;
    for (int i = 0; i < set->count; i++) {
        peri += distance(set->points[i], set->points[(i + 1) % set->count]);
    }
    return peri;
}

double area(PointSet* set) {
    double area = 0.0;
    for (int i = 0; i < set->count; i++) {
        area += (set->points[i].x * set->points[(i + 1) % set->count].y) -
                (set->points[(i + 1) % set->count].x * set->points[i].y);
    }
    return fabs(area) / 2.0;
}

void printPoints(PointSet* set) {
    printf("Points in the set:\n");
    for (int i = 0; i < set->count; i++) {
        printf("Point %d: (%.2f, %.2f)\n", i + 1, set->points[i].x, set->points[i].y);
    }
}

void readPoints(PointSet* set) {
    int numPoints;
    printf("Enter the number of points: ");
    scanf("%d", &numPoints);
    
    for (int i = 0; i < numPoints; i++) {
        double x, y;
        printf("Enter coordinates for point %d (x y): ", i + 1);
        scanf("%lf %lf", &x, &y);
        addPoint(set, x, y);
    }
}

void sortPointsByAngle(PointSet* set) {
    int pivotIndex = 0;
    Point pivot = set->points[pivotIndex];

    // Function to calculate the angle from the pivot point
    double angleFromPivot(Point p) {
        return atan2(p.y - pivot.y, p.x - pivot.x);
    }

    // Sorting using selection sort based on polar angle
    for (int i = 0; i < set->count - 1; i++) {
        for (int j = i + 1; j < set->count; j++) {
            if (angleFromPivot(set->points[j]) < angleFromPivot(set->points[i])) {
                Point temp = set->points[i];
                set->points[i] = set->points[j];
                set->points[j] = temp;
            }
        }
    }
}

int main() {
    PointSet set = {.count = 0};
    readPoints(&set);

    printf("\nBefore sorting by angle:\n");
    printPoints(&set);

    sortPointsByAngle(&set);
    printf("\nAfter sorting by angle:\n");
    printPoints(&set);

    double peri = perimeter(&set);
    printf("\nPerimeter of the polygon: %.2f\n", peri);

    double areaVal = area(&set);
    printf("Area of the polygon: %.2f\n", areaVal);

    return 0;
}