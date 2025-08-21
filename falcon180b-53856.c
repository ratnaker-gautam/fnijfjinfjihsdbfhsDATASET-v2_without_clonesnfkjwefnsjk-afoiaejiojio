//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point *points;
    int npoints;
} Polygon;

void read_points(Polygon *polygon) {
    printf("Enter the number of points: ");
    scanf("%d", &polygon->npoints);

    polygon->points = (Point *)malloc(polygon->npoints * sizeof(Point));

    for (int i = 0; i < polygon->npoints; i++) {
        printf("Enter the coordinates of point %d: ", i + 1);
        scanf("%lf %lf", &polygon->points[i].x, &polygon->points[i].y);
    }
}

double distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

double area(Polygon polygon) {
    double area = 0;
    int npoints = polygon.npoints;

    for (int i = 0; i < npoints; i++) {
        int j = (i + 1) % npoints;
        area += distance(polygon.points[i], polygon.points[j]) / 2;
    }

    return fabs(area) / 2;
}

double perimeter(Polygon polygon) {
    double perimeter = 0;
    int npoints = polygon.npoints;

    for (int i = 0; i < npoints; i++) {
        int j = (i + 1) % npoints;
        perimeter += distance(polygon.points[i], polygon.points[j]);
    }

    return perimeter;
}

int main() {
    Polygon polygon;
    read_points(&polygon);

    printf("Area: %.2lf\n", area(polygon));
    printf("Perimeter: %.2lf\n", perimeter(polygon));

    return 0;
}