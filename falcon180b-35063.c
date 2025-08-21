//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: relaxed
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

// Function to calculate the distance between two points
double distance(double x1, double y1, double x2, double y2) {
    return sqrt(pow(x2-x1, 2) + pow(y2-y1, 2));
}

// Function to calculate the area of a triangle
double triangle_area(double a, double b, double c) {
    double s = (a + b + c) / 2;
    return sqrt(s * (s - a) * (s - b) * (s - c));
}

// Function to calculate the perimeter of a triangle
double triangle_perimeter(double a, double b, double c) {
    return a + b + c;
}

// Function to calculate the coordinates of the centroid of a triangle
void centroid(double x1, double y1, double x2, double y2, double x3, double y3, double *cx, double *cy) {
    *cx = (x1 + x2 + x3) / 3;
    *cy = (y1 + y2 + y3) / 3;
}

int main() {
    double x1, y1, x2, y2, x3, y3;
    printf("Enter the coordinates of the first point: ");
    scanf("%lf %lf", &x1, &y1);
    printf("Enter the coordinates of the second point: ");
    scanf("%lf %lf", &x2, &y2);
    printf("Enter the coordinates of the third point: ");
    scanf("%lf %lf", &x3, &y3);

    // Calculate the distance between the three points
    double distance_12 = distance(x1, y1, x2, y2);
    double distance_13 = distance(x1, y1, x3, y3);
    double distance_23 = distance(x2, y2, x3, y3);

    // Calculate the area of the triangle
    double area = triangle_area(distance_12, distance_13, distance_23);

    // Calculate the perimeter of the triangle
    double perimeter = triangle_perimeter(distance_12, distance_13, distance_23);

    // Calculate the coordinates of the centroid of the triangle
    double cx, cy;
    centroid(x1, y1, x2, y2, x3, y3, &cx, &cy);

    // Print the results
    printf("The distance between point 1 and point 2 is %.2lf units.\n", distance_12);
    printf("The distance between point 1 and point 3 is %.2lf units.\n", distance_13);
    printf("The distance between point 2 and point 3 is %.2lf units.\n", distance_23);
    printf("The area of the triangle is %.2lf square units.\n", area);
    printf("The perimeter of the triangle is %.2lf units.\n", perimeter);
    printf("The coordinates of the centroid of the triangle are (%.2lf, %.2lf).\n", cx, cy);

    return 0;
}