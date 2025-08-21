//Falcon2-11B DATASET v1.0 Category: Procedural Space Adventure ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define constants
const int MAX_ROWS = 10;
const int MAX_COLS = 10;
const double RADIUS = 100;

// Define data structures
typedef struct {
    int rows;
    int cols;
    double radius;
} Space;

typedef struct {
    double x;
    double y;
    double z;
} Point;

// Define functions
Space createSpace(int rows, int cols, double radius) {
    Space space;
    space.rows = rows;
    space.cols = cols;
    space.radius = radius;
    return space;
}

void printSpace(Space space) {
    printf("Rows: %d\n", space.rows);
    printf("Cols: %d\n", space.cols);
    printf("Radius: %lf\n", space.radius);
}

void fillSpace(Space space, Point *points, int numPoints) {
    for (int i = 0; i < numPoints; i++) {
        double x = (double) rand() / RAND_MAX * space.cols - space.cols / 2;
        double y = (double) rand() / RAND_MAX * space.rows - space.rows / 2;
        double z = (double) rand() / RAND_MAX * space.radius;
        points[i].x = x;
        points[i].y = y;
        points[i].z = z;
    }
}

int main() {
    Space space = createSpace(MAX_ROWS, MAX_COLS, RADIUS);
    Point points[MAX_ROWS * MAX_COLS];
    int numPoints = MAX_ROWS * MAX_COLS;
    fillSpace(space, points, numPoints);

    // Print space dimensions
    printf("Space dimensions: %d x %d\n", space.rows, space.cols);

    // Print points
    for (int i = 0; i < numPoints; i++) {
        printf("Point %d: (%lf, %lf, %lf)\n", i, points[i].x, points[i].y, points[i].z);
    }

    return 0;
}