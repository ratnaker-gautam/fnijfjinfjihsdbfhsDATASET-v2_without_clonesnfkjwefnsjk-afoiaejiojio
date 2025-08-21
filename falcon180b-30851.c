//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846
#define MAX_POINTS 100000

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    int numPoints;
    Point *points;
} Polygon;

void readPoints(Polygon *polygon) {
    printf("Enter the number of points: ");
    scanf("%d", &polygon->numPoints);

    polygon->points = (Point *)malloc(polygon->numPoints * sizeof(Point));

    for (int i = 0; i < polygon->numPoints; i++) {
        printf("Enter point %d (x y): ", i + 1);
        scanf("%lf %lf", &polygon->points[i].x, &polygon->points[i].y);
    }
}

void calculateArea(Polygon *polygon) {
    double area = 0.0;
    int numPoints = polygon->numPoints;

    for (int i = 0; i < numPoints; i++) {
        int nextIndex = (i + 1) % numPoints;
        area += polygon->points[i].x * polygon->points[nextIndex].y - polygon->points[nextIndex].x * polygon->points[i].y;
    }

    area /= 2.0;
    printf("The area of the polygon is: %lf\n", area);
}

void calculatePerimeter(Polygon *polygon) {
    double perimeter = 0.0;
    int numPoints = polygon->numPoints;

    for (int i = 0; i < numPoints; i++) {
        int nextIndex = (i + 1) % numPoints;
        perimeter += sqrt(pow(polygon->points[i].x - polygon->points[nextIndex].x, 2.0) + pow(polygon->points[i].y - polygon->points[nextIndex].y, 2.0));
    }

    perimeter = perimeter / 2.0;
    printf("The perimeter of the polygon is: %lf\n", perimeter);
}

int main() {
    srand(time(NULL));

    Polygon polygon;
    readPoints(&polygon);

    calculateArea(&polygon);
    calculatePerimeter(&polygon);

    return 0;
}