//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_VERTEX 100

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point *vertices;
    int num_vertices;
} Polygon;

void read_polygon(Polygon *polygon) {
    printf("Enter the number of vertices: ");
    scanf("%d", &polygon->num_vertices);
    polygon->vertices = (Point *)malloc(polygon->num_vertices * sizeof(Point));
    for (int i = 0; i < polygon->num_vertices; i++) {
        printf("Enter vertex %d: ", i + 1);
        scanf("%d %d", &polygon->vertices[i].x, &polygon->vertices[i].y);
    }
}

void print_polygon(Polygon *polygon) {
    for (int i = 0; i < polygon->num_vertices; i++) {
        printf("(%d, %d) ", polygon->vertices[i].x, polygon->vertices[i].y);
    }
    printf("\n");
}

double calculate_area(Polygon *polygon) {
    double area = 0;
    for (int i = 0; i < polygon->num_vertices; i++) {
        int j = (i + 1) % polygon->num_vertices;
        area += polygon->vertices[i].x * polygon->vertices[j].y - polygon->vertices[j].x * polygon->vertices[i].y;
    }
    return abs(area) / 2;
}

double calculate_perimeter(Polygon *polygon) {
    double perimeter = 0;
    for (int i = 0; i < polygon->num_vertices; i++) {
        int j = (i + 1) % polygon->num_vertices;
        perimeter += sqrt(pow(polygon->vertices[i].x - polygon->vertices[j].x, 2) + pow(polygon->vertices[i].y - polygon->vertices[j].y, 2));
    }
    return perimeter;
}

int main() {
    Polygon polygon;
    read_polygon(&polygon);
    print_polygon(&polygon);
    printf("Area: %.2lf\n", calculate_area(&polygon));
    printf("Perimeter: %.2lf\n", calculate_perimeter(&polygon));
    return 0;
}