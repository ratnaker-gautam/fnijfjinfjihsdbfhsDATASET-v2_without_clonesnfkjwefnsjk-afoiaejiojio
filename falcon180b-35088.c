//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point* points;
    int size;
} Polygon;

void read_polygon(Polygon* polygon) {
    printf("Enter the number of vertices: ");
    scanf("%d", &polygon->size);
    polygon->points = (Point*)malloc(polygon->size * sizeof(Point));
    for (int i = 0; i < polygon->size; i++) {
        printf("Enter vertex %d (x y): ", i+1);
        scanf("%lf %lf", &polygon->points[i].x, &polygon->points[i].y);
    }
}

double distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

double area(Polygon* polygon) {
    double area = 0;
    for (int i = 0; i < polygon->size - 1; i++) {
        Point a = polygon->points[i];
        Point b = polygon->points[(i+1)%polygon->size];
        area += distance(a, b);
    }
    return area / 2;
}

double perimeter(Polygon* polygon) {
    double perimeter = 0;
    for (int i = 0; i < polygon->size; i++) {
        Point a = polygon->points[i];
        Point b = polygon->points[(i+1)%polygon->size];
        perimeter += distance(a, b);
    }
    return perimeter;
}

int main() {
    Polygon polygon;
    read_polygon(&polygon);
    printf("Area: %.2lf\n", area(&polygon));
    printf("Perimeter: %.2lf\n", perimeter(&polygon));
    return 0;
}