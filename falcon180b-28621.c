//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    int x;
    int y;
} Point;

// Function to calculate distance between two points
double distance(Point p1, Point p2) {
    int dx = p1.x - p2.x;
    int dy = p1.y - p2.y;
    return sqrt(dx*dx + dy*dy);
}

// Function to check if three points form a triangle
int isTriangle(Point p1, Point p2, Point p3) {
    double d1 = distance(p1, p2);
    double d2 = distance(p2, p3);
    double d3 = distance(p3, p1);

    if (d1 + d2 > d3 && d1 + d3 > d2 && d2 + d3 > d1) {
        return 1;
    } else {
        return 0;
    }
}

// Function to find the area of a triangle given its three vertices
double triangleArea(Point p1, Point p2, Point p3) {
    double d1 = distance(p1, p2);
    double d2 = distance(p2, p3);
    double d3 = distance(p3, p1);

    double s = (d1 + d2 + d3) / 2;
    return sqrt(s * (s - d1) * (s - d2) * (s - d3));
}

int main() {
    Point p1, p2, p3;

    // Get input from user for three points
    printf("Enter coordinates of first point: ");
    scanf("%d %d", &p1.x, &p1.y);
    printf("Enter coordinates of second point: ");
    scanf("%d %d", &p2.x, &p2.y);
    printf("Enter coordinates of third point: ");
    scanf("%d %d", &p3.x, &p3.y);

    // Check if the three points form a triangle
    if (isTriangle(p1, p2, p3)) {
        double area = triangleArea(p1, p2, p3);
        printf("The area of the triangle is: %.2lf\n", area);
    } else {
        printf("The three points do not form a triangle.\n");
    }

    return 0;
}