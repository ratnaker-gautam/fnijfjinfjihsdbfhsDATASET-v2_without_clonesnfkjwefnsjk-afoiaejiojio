//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    double a;
    double b;
    double c;
} Equation;

Equation equationFromPoints(Point p1, Point p2) {
    Equation eq;
    eq.a = p2.y - p1.y;
    eq.b = p1.x - p2.x;
    eq.c = 2 * atan2(sqrt(pow(eq.b, 2) + pow(eq.a, 2)), eq.a);
    return eq;
}

void solveEquation(Equation eq, double x, double *y) {
    double a = eq.a;
    double b = eq.b;
    double c = eq.c;

    *y = (-b + sqrt(pow(b, 2) - 4 * a * c)) / (2 * a);
}

int main() {
    int n;
    scanf("%d", &n);

    Point points[n];
    for (int i = 0; i < n; i++) {
        scanf("%lf %lf", &points[i].x, &points[i].y);
    }

    Equation eq = equationFromPoints(points[0], points[1]);
    double x, y;
    for (int i = 0; i < 100; i++) {
        x = 0;
        solveEquation(eq, x, &y);
        printf("%lf %lf\n", x, y);
    }

    return 0;
}