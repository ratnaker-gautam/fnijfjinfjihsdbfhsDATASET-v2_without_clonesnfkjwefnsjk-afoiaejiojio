//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double x, y;
} Point;

typedef struct {
    Point vertices[3];
} Triangle;

double distance(Point a, Point b) {
    return sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2));
}

double triangleArea(Triangle t) {
    double a = distance(t.vertices[0], t.vertices[1]);
    double b = distance(t.vertices[1], t.vertices[2]);
    double c = distance(t.vertices[2], t.vertices[0]);
    double s = (a + b + c) / 2;
    return sqrt(s * (s - a) * (s - b) * (s - c));
}

int isPointInTriangle(Point p, Triangle t) {
    double areaOriginal = triangleArea(t);
    Triangle t1 = { { t.vertices[0], t.vertices[1], p } };
    Triangle t2 = { { t.vertices[1], t.vertices[2], p } };
    Triangle t3 = { { t.vertices[2], t.vertices[0], p } };

    double area1 = triangleArea(t1);
    double area2 = triangleArea(t2);
    double area3 = triangleArea(t3);

    return fabs(areaOriginal - (area1 + area2 + area3)) < 1e-9;
}

void printTriangle(Triangle t) {
    printf("Triangle vertices:\n");
    for (int i = 0; i < 3; i++) {
        printf("Vertex %d: (%.2f, %.2f)\n", i + 1, t.vertices[i].x, t.vertices[i].y);
    }
}

int main() {
    Triangle t = { { {0, 0}, {5, 0}, {2.5, 4} } };
    Point p = {2.5, 1}; 

    printTriangle(t);
    
    if (isPointInTriangle(p, t)) {
        printf("The point (%.2f, %.2f) lies inside the triangle.\n", p.x, p.y);
    } else {
        printf("The point (%.2f, %.2f) does not lie inside the triangle.\n", p.x, p.y);
    }

    p = (Point){5, 5}; // Point outside of triangle

    if (isPointInTriangle(p, t)) {
        printf("The point (%.2f, %.2f) lies inside the triangle.\n", p.x, p.y);
    } else {
        printf("The point (%.2f, %.2f) does not lie inside the triangle.\n", p.x, p.y);
    }

    Point *vertices = (Point *)malloc(3 * sizeof(Point));
    
    vertices[0] = (Point){0, 0};
    vertices[1] = (Point){5, 0};
    vertices[2] = (Point){2.5, 4};

    Triangle triDynamic = { { vertices[0], vertices[1], vertices[2] } };
    printTriangle(triDynamic);

    double area = triangleArea(triDynamic);
    printf("Area of Triangle: %.2f\n", area);

    free(vertices);

    return 0;
}