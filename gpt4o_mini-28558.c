//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point vertices[MAX_POINTS];
    int num_vertices;
} Polygon;

// Function prototypes
void inputPolygon(Polygon *p);
void printPolygon(const Polygon *p);
double calculateArea(const Polygon *p);
double calculatePerimeter(const Polygon *p);
int isPointInside(const Polygon *p, Point pt);
double calculateDistance(Point a, Point b);

int main() {
    Polygon polygon;
    Point testPoint;

    printf("Input the number of vertices in the polygon (max %d): ", MAX_POINTS);
    scanf("%d", &polygon.num_vertices);
    if (polygon.num_vertices < 3 || polygon.num_vertices > MAX_POINTS) {
        printf("Invalid number of vertices. A polygon must have at least 3 vertices and can have up to %d.\n", MAX_POINTS);
        return 1;
    }

    inputPolygon(&polygon);
    printPolygon(&polygon);

    double area = calculateArea(&polygon);
    double perimeter = calculatePerimeter(&polygon);
    
    printf("Area of the polygon: %.2f\n", area);
    printf("Perimeter of the polygon: %.2f\n", perimeter);

    printf("Enter the point to test (x y): ");
    scanf("%lf %lf", &testPoint.x, &testPoint.y);

    if (isPointInside(&polygon, testPoint)) {
        printf("The point (%.2f, %.2f) is inside the polygon.\n", testPoint.x, testPoint.y);
    } else {
        printf("The point (%.2f, %.2f) is outside the polygon.\n", testPoint.x, testPoint.y);
    }

    return 0;
}

void inputPolygon(Polygon *p) {
    printf("Enter the coordinates of the vertices (x y):\n");
    for (int i = 0; i < p->num_vertices; i++) {
        printf("Vertex %d: ", i + 1);
        scanf("%lf %lf", &p->vertices[i].x, &p->vertices[i].y);
    }
}

void printPolygon(const Polygon *p) {
    printf("Polygon vertices:\n");
    for (int i = 0; i < p->num_vertices; i++) {
        printf("Vertex %d: (%.2f, %.2f)\n", i + 1, p->vertices[i].x, p->vertices[i].y);
    }
}

double calculateArea(const Polygon *p) {
    double area = 0.0;
    for (int i = 0; i < p->num_vertices; i++) {
        int j = (i + 1) % p->num_vertices;  // next vertex
        area += (p->vertices[i].x * p->vertices[j].y) - (p->vertices[j].x * p->vertices[i].y);
    }
    return fabs(area) / 2.0;
}

double calculatePerimeter(const Polygon *p) {
    double perimeter = 0.0;
    for (int i = 0; i < p->num_vertices; i++) {
        int j = (i + 1) % p->num_vertices;  // next vertex
        perimeter += calculateDistance(p->vertices[i], p->vertices[j]);
    }
    return perimeter;
}

double calculateDistance(Point a, Point b) {
    return sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2));
}

int isPointInside(const Polygon *p, Point pt) {
    int count = 0;
    for (int i = 0; i < p->num_vertices; i++) {
        int j = (i + 1) % p->num_vertices;
        if (((p->vertices[i].y > pt.y) != (p->vertices[j].y > pt.y)) &&
            (pt.x < (p->vertices[j].x - p->vertices[i].x) * (pt.y - p->vertices[i].y) / (p->vertices[j].y - p->vertices[i].y) + p->vertices[i].x)) {
            count++;
        }
    }
    return count % 2; // Point is inside if count is odd
}