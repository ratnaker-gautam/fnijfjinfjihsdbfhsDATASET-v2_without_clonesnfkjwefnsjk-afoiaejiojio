//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/* Define the maximum number of points to be plotted */
#define MAX_POINTS 100

/* Define the maximum value of x */
#define MAX_X 10.0

/* Define the maximum value of y */
#define MAX_Y 20.0

/* Define the maximum value of z */
#define MAX_Z 30.0

/* Define the number of points to be plotted */
#define NUM_POINTS 50

/* Define the arrays to hold the x, y, and z coordinates of the points */
double x[NUM_POINTS];
double y[NUM_POINTS];
double z[NUM_POINTS];

/* Define the function to be plotted */
double f(double x, double y, double z) {
    return x * sin(y) + z * cos(x);
}

/* Define the main function */
int main() {
    /* Initialize the arrays */
    int i;
    for (i = 0; i < NUM_POINTS; i++) {
        x[i] = (double)i / (NUM_POINTS - 1) * MAX_X;
        y[i] = (double)i / (NUM_POINTS - 1) * MAX_Y;
        z[i] = (double)i / (NUM_POINTS - 1) * MAX_Z;
    }

    /* Plot the function */
    int j;
    for (i = 0; i < NUM_POINTS; i++) {
        for (j = 0; j < NUM_POINTS; j++) {
            printf("%f ", f(x[i], y[j], z[j]));
        }
        printf("\n");
    }

    return 0;
}