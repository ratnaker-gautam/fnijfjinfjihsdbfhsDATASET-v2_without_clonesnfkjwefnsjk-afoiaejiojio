//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_SIZE 1000
#define PI 3.14159

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point vertices[MAX_SIZE];
    int size;
} Polygon;

void initPolygon(Polygon* polygon) {
    polygon->size = 0;
}

void addVertex(Polygon* polygon, double x, double y) {
    Point vertex;
    vertex.x = x;
    vertex.y = y;
    polygon->vertices[polygon->size++] = vertex;
}

void calculateArea(Polygon* polygon) {
    double area = 0.0;
    int i, j;
    for (i = 0, j = polygon->size - 1; i < polygon->size; j = i++) {
        area += polygon->vertices[i].x * polygon->vertices[j].y - polygon->vertices[j].x * polygon->vertices[i].y;
    }
    area /= 2.0;
    printf("Area: %.2f\n", area);
}

void calculatePerimeter(Polygon* polygon) {
    double perimeter = 0.0;
    int i;
    for (i = 0; i < polygon->size; i++) {
        perimeter += sqrt(pow(polygon->vertices[i].x - polygon->vertices[(i + 1) % polygon->size].x, 2.0) + pow(polygon->vertices[i].y - polygon->vertices[(i + 1) % polygon->size].y, 2.0));
    }
    perimeter = perimeter / 2.0;
    printf("Perimeter: %.2f\n", perimeter);
}

int main() {
    Polygon polygon;
    initPolygon(&polygon);
    addVertex(&polygon, 0, 0);
    addVertex(&polygon, 1, 0);
    addVertex(&polygon, 1, 1);
    addVertex(&polygon, 0, 1);
    calculateArea(&polygon);
    calculatePerimeter(&polygon);
    return 0;
}