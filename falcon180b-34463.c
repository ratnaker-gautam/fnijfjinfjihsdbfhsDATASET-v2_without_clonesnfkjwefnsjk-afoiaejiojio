//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Function to calculate the distance between two points
double distance(double x1, double y1, double x2, double y2) {
    return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
}

// Function to calculate the area of a triangle given its vertices
double triangle_area(double x1, double y1, double x2, double y2, double x3, double y3) {
    double d1 = distance(x1, y1, x2, y2);
    double d2 = distance(x2, y2, x3, y3);
    double d3 = distance(x3, y3, x1, y1);

    double s = (d1 + d2 + d3) / 2; // semi-perimeter

    return sqrt(s * (s - d1) * (s - d2) * (s - d3)); // Heron's formula
}

// Function to calculate the perimeter of a polygon given its vertices
double polygon_perimeter(int n, double x[], double y[]) {
    double perimeter = 0;

    for (int i = 0; i < n; i++) {
        if (i == n - 1) {
            perimeter += distance(x[i], y[i], x[0], y[0]);
        } else {
            perimeter += distance(x[i], y[i], x[i + 1], y[i + 1]);
        }
    }

    return perimeter;
}

// Function to calculate the area of a polygon given its vertices
double polygon_area(int n, double x[], double y[]) {
    double area = 0;

    for (int i = 0; i < n; i++) {
        area += (x[i] * y[i + 1]) - (x[i + 1] * y[i]);
    }

    return abs(area) / 2;
}

int main() {
    int n;
    printf("Enter the number of vertices: ");
    scanf("%d", &n);

    double x[n], y[n];
    printf("Enter the coordinates of the vertices:\n");

    for (int i = 0; i < n; i++) {
        scanf("%lf %lf", &x[i], &y[i]);
    }

    printf("The perimeter of the polygon is: %lf\n", polygon_perimeter(n, x, y));
    printf("The area of the polygon is: %lf\n", polygon_area(n, x, y));

    return 0;
}