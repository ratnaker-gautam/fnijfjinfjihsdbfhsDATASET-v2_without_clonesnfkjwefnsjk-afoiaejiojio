//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point *points;
    int numPoints;
} Polygon;

void readPoints(Polygon *polygon) {
    printf("Enter the number of points: ");
    scanf("%d", &polygon->numPoints);
    polygon->points = (Point *)malloc(polygon->numPoints * sizeof(Point));
    for (int i = 0; i < polygon->numPoints; i++) {
        printf("Enter the coordinates of point %d: ", i + 1);
        scanf("%lf %lf", &polygon->points[i].x, &polygon->points[i].y);
    }
}

double distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

double area(Polygon polygon) {
    double area = 0;
    for (int i = 0; i < polygon.numPoints - 1; i++) {
        area += distance(polygon.points[i], polygon.points[i + 1]) / 2;
    }
    return fabs(area) * 2;
}

void printPolygon(Polygon polygon) {
    for (int i = 0; i < polygon.numPoints; i++) {
        printf("(%lf, %lf) ", polygon.points[i].x, polygon.points[i].y);
    }
    printf("\n");
}

int main() {
    Polygon polygon;
    readPoints(&polygon);
    printf("The area of the polygon is: %lf\n", area(polygon));
    printPolygon(polygon);
    return 0;
}