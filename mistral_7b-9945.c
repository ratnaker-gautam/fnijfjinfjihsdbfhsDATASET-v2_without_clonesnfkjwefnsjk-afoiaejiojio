//MISTRAL-7B DATASET v1.0 Category: Geometric algorithms ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100

typedef struct {
    double x, y, z;
} Point;

Point points[MAX_POINTS];
double a, b, c, d;

void normalize(double *x, double *y, double *z) {
    double len = sqrt(pow(*x, 2) + pow(*y, 2) + pow(*z, 2));
    *x /= len;
    *y /= len;
    *z /= len;
}

void calculatePlaneEquation(Point p1, Point p2, Point p3) {
    Point normal;
    double edge1_x = p2.x - p1.x;
    double edge1_y = p2.y - p1.y;
    double edge1_z = p2.z - p1.z;

    Point edge2;
    edge2.x = p3.x - p1.x;
    edge2.y = p3.y - p1.y;
    edge2.z = p3.z - p1.z;

    normal.x = edge1_y * edge2.z - edge1_z * edge2.y;
    normal.y = edge1_z * edge2.x - edge1_x * edge2.z;
    normal.z = edge1_x * edge2.y - edge1_y * edge2.x;

    normalize(&normal.x, &normal.y, &normal.z);

    d = p1.x * normal.x + p1.y * normal.y + p1.z * normal.z;
    a = normal.x;
    b = normal.y;
    c = normal.z;
}

int main() {
    int i, n;
    double x, y, z;

    printf("Enter the number of points: ");
    scanf("%d", &n);

    printf("Enter the coordinates of the points:\n");
    for (i = 0; i < n; i++) {
        scanf("%lf %lf %lf", &x, &y, &z);
        points[i] = (Point) {x, y, z};
    }

    calculatePlaneEquation(points[0], points[1], points[n - 1]);

    printf("The equation of the plane is: %g*x + %g*y + %g*z + %g = 0\n", a, b, c, d);

    return 0;
}