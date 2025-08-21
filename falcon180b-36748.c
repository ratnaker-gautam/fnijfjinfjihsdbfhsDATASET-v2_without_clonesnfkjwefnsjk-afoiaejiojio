//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 1000

typedef struct {
    int x;
    int y;
} Point;

void generatePoints(Point points[], int numPoints) {
    srand(time(NULL));
    for (int i = 0; i < numPoints; i++) {
        points[i].x = rand() % 1000;
        points[i].y = rand() % 1000;
    }
}

void printPoints(Point points[], int numPoints) {
    for (int i = 0; i < numPoints; i++) {
        printf("(%d, %d)\n", points[i].x, points[i].y);
    }
}

void getClosestPair(Point points[], int numPoints, int *index1, int *index2, double *distance) {
    double minDistance = 999999;
    *index1 = 0;
    *index2 = 1;
    for (int i = 1; i < numPoints; i++) {
        for (int j = i + 1; j < numPoints; j++) {
            double currentDistance = sqrt(pow(points[i].x - points[j].x, 2) + pow(points[i].y - points[j].y, 2));
            if (currentDistance < minDistance) {
                minDistance = currentDistance;
                *index1 = i;
                *index2 = j;
            }
        }
    }
    *distance = minDistance;
}

int main() {
    Point points[MAX_POINTS];
    int numPoints = 10;
    generatePoints(points, numPoints);
    printPoints(points, numPoints);
    int index1, index2;
    double distance;
    getClosestPair(points, numPoints, &index1, &index2, &distance);
    printf("The closest pair of points is (%d, %d) and (%d, %d) with a distance of %.2f\n", points[index1].x, points[index1].y, points[index2].x, points[index2].y, distance);
    return 0;
}