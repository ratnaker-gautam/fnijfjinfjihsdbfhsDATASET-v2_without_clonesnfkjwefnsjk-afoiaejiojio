//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct Point {
    double x;
    double y;
} Point;

typedef struct Triangle {
    Point p1;
    Point p2;
    Point p3;
} Triangle;

double distance(Point a, Point b) {
    return sqrt(pow(b.x - a.x, 2) + pow(b.y - a.y, 2));
}

double trianglePerimeter(Triangle t) {
    return distance(t.p1, t.p2) + distance(t.p2, t.p3) + distance(t.p3, t.p1);
}

double triangleArea(Triangle t) {
    double s = trianglePerimeter(t) / 2; // Semi-perimeter
    return sqrt(s * (s - distance(t.p1, t.p2)) * (s - distance(t.p2, t.p3)) * (s - distance(t.p3, t.p1)));
}

void displayTriangle(Triangle t) {
    printf("Triangle Vertices:\n");
    printf("P1: (%.2f, %.2f)\n", t.p1.x, t.p1.y);
    printf("P2: (%.2f, %.2f)\n", t.p2.x, t.p2.y);
    printf("P3: (%.2f, %.2f)\n", t.p3.x, t.p3.y);
    printf("Perimeter: %.2f\n", trianglePerimeter(t));
    printf("Area: %.2f\n", triangleArea(t));
}

Triangle generateRandomTriangle() {
    Triangle t;
    t.p1.x = ((double)rand() / RAND_MAX) * 100;
    t.p1.y = ((double)rand() / RAND_MAX) * 100;
    
    t.p2.x = ((double)rand() / RAND_MAX) * 100;
    t.p2.y = ((double)rand() / RAND_MAX) * 100;
    
    t.p3.x = ((double)rand() / RAND_MAX) * 100;
    t.p3.y = ((double)rand() / RAND_MAX) * 100;

    return t;
}

int isPointInTriangle(Point p, Triangle t) {
    double areaABP = triangleArea((Triangle){t.p1, t.p2, p});
    double areaBCP = triangleArea((Triangle){t.p2, t.p3, p});
    double areaCAP = triangleArea((Triangle){t.p3, t.p1, p});
    
    double totalArea = triangleArea(t);
    
    return fabs((areaABP + areaBCP + areaCAP) - totalArea) < 1e-9;
}

void testPointInTriangle() {
    Triangle t = generateRandomTriangle();
    displayTriangle(t);
    
    Point testPoint;
    printf("Enter test point (x y): ");
    scanf("%lf %lf", &testPoint.x, &testPoint.y);
    
    if (isPointInTriangle(testPoint, t)) {
        printf("The point (%.2f, %.2f) is inside the triangle.\n", testPoint.x, testPoint.y);
    } else {
        printf("The point (%.2f, %.2f) is outside the triangle.\n", testPoint.x, testPoint.y);
    }
}

int main() {
    srand(time(NULL));
    char option;
    
    do {
        testPointInTriangle();
        printf("Do you want to test another point? (Y/N): ");
        scanf(" %c", &option);
    } while(option == 'Y' || option == 'y');
    
    printf("Thank you for using the Triangle Tester!\n");
    return 0;
}