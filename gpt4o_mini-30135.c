//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX 100

typedef struct {
    double x, y;
} Point;

typedef struct {
    Point vertices[MAX];
    int n;
} Polygon;


void inputPolygon(Polygon *poly) {
    printf("Enter number of vertices: ");
    scanf("%d", &poly->n);
    
    if (poly->n > MAX) {
        printf("Number of vertices cannot exceed %d\n", MAX);
        exit(1);
    }

    for (int i = 0; i < poly->n; i++) {
        printf("Enter vertex %d (x y): ", i + 1);
        scanf("%lf %lf", &poly->vertices[i].x, &poly->vertices[i].y);
    }
}

double areaOfPolygon(Polygon *poly) {
    double area = 0.0;
    int j = poly->n - 1;

    for (int i = 0; i < poly->n; i++) {
        area += (poly->vertices[j].x + poly->vertices[i].x) * (poly->vertices[j].y - poly->vertices[i].y);
        j = i;
    }

    return fabs(area) / 2.0;
}

void displayPolygon(Polygon *poly) {
    printf("Polygon vertices:\n");
    for (int i = 0; i < poly->n; i++) {
        printf("(%lf, %lf)\n", poly->vertices[i].x, poly->vertices[i].y);
    }
}

double distance(Point a, Point b) {
    return sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2));
}

void perimeterOfPolygon(Polygon *poly) {
    double perimeter = 0.0;
    
    for (int i = 0; i < poly->n; i++) {
        perimeter += distance(poly->vertices[i], poly->vertices[(i + 1) % poly->n]);
    }

    printf("Perimeter of the polygon: %lf\n", perimeter);
}

int isPointInsidePolygon(Polygon *poly, Point p) {
    int count = 0;
    double x_inter;
    for (int i = 0; i < poly->n; i++) {
        Point v1 = poly->vertices[i];
        Point v2 = poly->vertices[(i + 1) % poly->n];

        if ((v1.y > p.y) != (v2.y > p.y)) {
            x_inter = (v2.x - v1.x) * (p.y - v1.y) / (v2.y - v1.y) + v1.x;
            if (p.x < x_inter)
                count++;
        }
    }
    return count % 2; // odd count means inside
}

void testPointInsidePolygon(Polygon *poly) {
    Point p;
    printf("Enter the point to test (x y): ");
    scanf("%lf %lf", &p.x, &p.y);

    if (isPointInsidePolygon(poly, p)) {
        printf("Point (%lf, %lf) is inside the polygon.\n", p.x, p.y);
    } else {
        printf("Point (%lf, %lf) is outside the polygon.\n", p.x, p.y);
    }
}

int main() {
    Polygon poly;
    inputPolygon(&poly);
    
    displayPolygon(&poly);
    
    double area = areaOfPolygon(&poly);
    printf("Area of the polygon: %lf\n", area);
    
    perimeterOfPolygon(&poly);
    
    testPointInsidePolygon(&poly);
    
    return 0;
}