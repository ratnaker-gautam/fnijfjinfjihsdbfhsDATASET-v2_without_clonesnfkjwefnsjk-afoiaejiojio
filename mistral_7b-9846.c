//MISTRAL-7B DATASET v1.0 Category: Geometric algorithms ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to find the distance between two points
double distance(double x1, double y1, double x2, double y2) {
    double dist;
    dist = sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
    return dist;
}

// Function to find the midpoint of a line segment
void midpoint(double x1, double y1, double x2, double y2, double *mx, double *my) {
    double mxd, myd;
    mxd = (x1 + x2) / 2;
    myd = (y1 + y2) / 2;
    *mx = mxd;
    *my = myd;
}

int main() {
    double x1, y1, x2, y2, mx, my, dist;
    // Input the coordinates of the two points
    printf("Enter the coordinates of the first point (x, y): ");
    scanf("%lf %lf", &x1, &y1);
    printf("Enter the coordinates of the second point (x, y): ");
    scanf("%lf %lf", &x2, &y2);

    // Find the midpoint of the line segment
    midpoint(x1, y1, x2, y2, &mx, &my);

    // Print the midpoint
    printf("The midpoint of the line segment is (%lf, %lf)\n", mx, my);

    // Find the distance between the two points
    dist = distance(x1, y1, x2, y2);

    // Print the distance
    printf("The distance between the two points is %.2lf units\n", dist);

    // Declare two variables to represent the love points
    double lovex, lovey;

    // Set the love points to be the average of the given points
    lovex = (x1 + x2) / 2;
    lovey = (y1 + y2) / 2;

    // Print a romantic message
    printf("\nTwo hearts beats as one,\n");
    printf("In the same spot on the map,\n");
    printf("Where %lf and %lf,\n", lovex, lovey);
    printf("Lies the love point, the sweetest cap,\n");
    printf("For every step, they take,\n");
    printf("Towards the future, hand in hand,\n");
    printf("They will never lose sight of their grand plan.\n");

    return 0;
}