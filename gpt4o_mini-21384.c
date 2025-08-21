//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point* vertices;
    int vertexCount;
} Polygon;

// Function prototypes
Polygon createPolygon(int vertexCount);
void freePolygon(Polygon* poly);
void printPolygon(const Polygon* poly);
double calculatePerimeter(const Polygon* poly);
double calculateArea(const Polygon* poly);
double calculateDistance(Point a, Point b);
void inputPolygonVertices(Polygon* poly);

int main() {
    int vertexCount;

    printf("Welcome to the Polygon Calculation Program!\n");
    printf("How many vertices does your polygon have? ");
    scanf("%d", &vertexCount);

    if (vertexCount < 3) {
        printf("A polygon must have at least 3 vertices! Exiting.\n");
        return 1;
    }

    Polygon poly = createPolygon(vertexCount);
    inputPolygonVertices(&poly);

    printf("You have created the following polygon:\n");
    printPolygon(&poly);

    double perimeter = calculatePerimeter(&poly);
    double area = calculateArea(&poly);

    printf("Perimeter of the polygon: %.2f\n", perimeter);
    printf("Area of the polygon: %.2f\n", area);

    freePolygon(&poly);
    return 0;
}

Polygon createPolygon(int vertexCount) {
    Polygon poly;
    poly.vertexCount = vertexCount;
    poly.vertices = (Point*)malloc(vertexCount * sizeof(Point));
    if (poly.vertices == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(1);
    }
    return poly;
}

void freePolygon(Polygon* poly) {
    free(poly->vertices);
    poly->vertices = NULL;
    poly->vertexCount = 0;
}

void printPolygon(const Polygon* poly) {
    for (int i = 0; i < poly->vertexCount; i++) {
        printf("Vertex %d: (%.2f, %.2f)\n", i + 1, poly->vertices[i].x, poly->vertices[i].y);
    }
}

double calculateDistance(Point a, Point b) {
    return sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2));
}

double calculatePerimeter(const Polygon* poly) {
    double perimeter = 0.0;
    for (int i = 0; i < poly->vertexCount; i++) {
        perimeter += calculateDistance(poly->vertices[i], poly->vertices[(i + 1) % poly->vertexCount]);
    }
    return perimeter;
}

double calculateArea(const Polygon* poly) {
    double area = 0.0;
    for (int i = 0; i < poly->vertexCount; i++) {
        area += (poly->vertices[i].x * poly->vertices[(i + 1) % poly->vertexCount].y) -
                (poly->vertices[(i + 1) % poly->vertexCount].x * poly->vertices[i].y);
    }
    return fabs(area) / 2.0;
}

void inputPolygonVertices(Polygon* poly) {
    for (int i = 0; i < poly->vertexCount; i++) {
        printf("Enter coordinates for vertex %d (x y): ", i + 1);
        scanf("%lf %lf", &poly->vertices[i].x, &poly->vertices[i].y);
    }
}