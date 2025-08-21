//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 1000

// Structure for a point in 2D space
typedef struct {
    double x;
    double y;
} Point;

// Function to calculate the distance between two points
double distance(Point p1, Point p2) {
    return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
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

// Function to find the convex hull of a set of points
void convexHull(Point points[], int n) {
    int i, j, k;
    Point hull[MAX_POINTS];
    int hullSize = 0;

    // Initialize the hull with the first three points
    hull[hullSize++] = points[0];
    hull[hullSize++] = points[1];
    hull[hullSize++] = points[2];

    for (i = 3; i < n; i++) {
        while (hullSize >= 2 && isTriangle(hull[hullSize - 2], hull[hullSize - 1], points[i]) == 0) {
            hullSize--;
        }
        hull[hullSize++] = points[i];
    }

    // Print the convex hull
    printf("Convex hull:\n");
    for (i = 0; i < hullSize; i++) {
        printf("(%lf, %lf)\n", hull[i].x, hull[i].y);
    }
}

// Main function to read points from user input and call the convexHull function
int main() {
    int n;
    Point points[MAX_POINTS];

    printf("Enter the number of points (maximum %d):\n", MAX_POINTS - 1);
    scanf("%d", &n);

    printf("Enter the coordinates of each point:\n");
    for (int i = 0; i < n; i++) {
        scanf("%lf %lf", &points[i].x, &points[i].y);
    }

    convexHull(points, n);

    return 0;
}