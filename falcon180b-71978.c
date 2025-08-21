//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate distance between two points
double distance(double x1, double y1, double x2, double y2) {
    return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
}

// Function to check if two lines intersect
int intersect(double x1, double y1, double x2, double y2, double x3, double y3, double x4, double y4) {
    // Calculate the slopes of the two lines
    double m1 = (y2 - y1) / (x2 - x1);
    double m2 = (y4 - y3) / (x4 - x3);

    // Calculate the y-intercepts of the two lines
    double b1 = y1 - m1 * x1;
    double b2 = y3 - m2 * x3;

    // Check if the lines are parallel
    if (m1 == m2) {
        return 0;
    }

    // Calculate the x-coordinate of the intersection point
    double x = (b2 - b1) / (m1 - m2);

    // Calculate the y-coordinate of the intersection point
    double y = m1 * x + b1;

    // Check if the intersection point lies on both lines
    if (distance(x1, y1, x, y) <= distance(x1, y1, x2, y2) && distance(x3, y3, x, y) <= distance(x3, y3, x4, y4)) {
        return 1;
    }

    return 0;
}

int main() {
    // Define the coordinates of the two lines
    double x1 = 0, y1 = 0, x2 = 3, y2 = 4, x3 = 6, y3 = 0, x4 = 9, y4 = 2;

    // Check if the lines intersect
    if (intersect(x1, y1, x2, y2, x3, y3, x4, y4)) {
        printf("The lines intersect.\n");
    } else {
        printf("The lines do not intersect.\n");
    }

    return 0;
}