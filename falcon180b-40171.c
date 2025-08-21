//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 1000

typedef struct {
    double x, y;
} Point;

typedef struct {
    int numPoints;
    Point points[MAX_POINTS];
} Polygon;

void readPoints(Polygon* polygon) {
    int numPoints = 0;

    printf("Enter the number of points in the polygon: ");
    scanf("%d", &numPoints);

    for (int i = 0; i < numPoints; i++) {
        Point point;

        printf("Enter the x and y coordinates of point %d: ", i+1);
        scanf("%lf %lf", &point.x, &point.y);

        polygon->points[i] = point;
    }

    polygon->numPoints = numPoints;
}

void calculateArea(Polygon* polygon) {
    double area = 0;
    int numPoints = polygon->numPoints;

    for (int i = 0; i < numPoints; i++) {
        int next = (i + 1) % numPoints;
        Point p1 = polygon->points[i];
        Point p2 = polygon->points[next];

        area += p1.x * p2.y - p2.x * p1.y;
    }

    area /= 2;
    printf("The area of the polygon is %.2lf\n", area);
}

void calculatePerimeter(Polygon* polygon) {
    double perimeter = 0;
    int numPoints = polygon->numPoints;

    for (int i = 0; i < numPoints; i++) {
        int next = (i + 1) % numPoints;
        Point p1 = polygon->points[i];
        Point p2 = polygon->points[next];

        double distance = sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
        perimeter += distance;
    }

    perimeter = perimeter / 2;
    printf("The perimeter of the polygon is %.2lf\n", perimeter);
}

int main() {
    Polygon polygon;

    readPoints(&polygon);

    printf("Do you want to calculate the area of the polygon? (y/n): ");
    char choice = getchar();

    if (choice == 'y' || choice == 'Y') {
        calculateArea(&polygon);
    }

    printf("Do you want to calculate the perimeter of the polygon? (y/n): ");
    choice = getchar();

    if (choice == 'y' || choice == 'Y') {
        calculatePerimeter(&polygon);
    }

    return 0;
}