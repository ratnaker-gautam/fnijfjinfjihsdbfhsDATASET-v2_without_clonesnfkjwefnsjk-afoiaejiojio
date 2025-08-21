//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point *points;
    int size;
} Polygon;

Polygon* createPolygon(int size) {
    Polygon *polygon = (Polygon *)malloc(sizeof(Polygon));
    if (!polygon) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    polygon->size = size;
    polygon->points = (Point *)malloc(size * sizeof(Point));
    if (!polygon->points) {
        printf("Memory allocation failed!\n");
        free(polygon);
        exit(1);
    }
    return polygon;
}

void freePolygon(Polygon *polygon) {
    free(polygon->points);
    free(polygon);
}

void inputPolygon(Polygon *polygon) {
    printf("Enter the coordinates of the polygon vertices:\n");
    for (int i = 0; i < polygon->size; i++) {
        printf("Point %d (x y): ", i + 1);
        scanf("%lf %lf", &polygon->points[i].x, &polygon->points[i].y);
    }
}

double distance(Point a, Point b) {
    return sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2));
}

double perimeter(Polygon *polygon) {
    double peri = 0.0;
    for (int i = 0; i < polygon->size; i++) {
        peri += distance(polygon->points[i], polygon->points[(i + 1) % polygon->size]);
    }
    return peri;
}

double area(Polygon *polygon) {
    double area = 0.0;
    int j = polygon->size - 1;

    for (int i = 0; i < polygon->size; i++) {
        area += (polygon->points[j].x + polygon->points[i].x) * (polygon->points[j].y - polygon->points[i].y);
        j = i;  // j is previous vertex to i
    }
    return fabs(area) / 2.0;
}

void printPolygon(const Polygon *polygon) {
    printf("Polygon vertices:\n");
    for (int i = 0; i < polygon->size; i++) {
        printf("Vertex %d: (%.2f, %.2f)\n", i + 1, polygon->points[i].x, polygon->points[i].y);
    }
}

int main() {
    int numVertices;
    
    printf("Enter the number of vertices of the polygon: ");
    scanf("%d", &numVertices);
    
    if (numVertices < 3) {
        printf("A polygon must have at least 3 vertices.\n");
        return 1;
    }

    Polygon *polygon = createPolygon(numVertices);
    inputPolygon(polygon);
    printPolygon(polygon);

    double peri = perimeter(polygon);
    double areaValue = area(polygon);

    printf("Perimeter of the polygon: %.2f\n", peri);
    printf("Area of the polygon: %.2f\n", areaValue);
    
    freePolygon(polygon);
    return 0;
}