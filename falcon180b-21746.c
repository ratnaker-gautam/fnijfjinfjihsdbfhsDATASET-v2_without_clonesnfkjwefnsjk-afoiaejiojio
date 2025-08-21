//Falcon-180B DATASET v1.0 Category: Sorting ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Struct for defining a point in 2D space
typedef struct {
    int x;
    int y;
} Point;

// Function for generating random points within a given range
void generateRandomPoints(int numPoints, int minX, int maxX, int minY, int maxY, Point points[]) {
    srand(time(NULL));
    for (int i = 0; i < numPoints; i++) {
        points[i].x = rand() % (maxX - minX + 1) + minX;
        points[i].y = rand() % (maxY - minY + 1) + minY;
    }
}

// Function for sorting points by their distance from a given center point
void sortPointsByDistance(int numPoints, Point center, Point points[]) {
    for (int i = 0; i < numPoints - 1; i++) {
        for (int j = i + 1; j < numPoints; j++) {
            if (getDistance(center, points[j]) < getDistance(center, points[i])) {
                Point temp = points[i];
                points[i] = points[j];
                points[j] = temp;
            }
        }
    }
}

// Function for calculating the distance between two points
int getDistance(Point p1, Point p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

// Function for printing the sorted points
void printSortedPoints(int numPoints, Point points[]) {
    for (int i = 0; i < numPoints; i++) {
        printf("(%d, %d)\n", points[i].x, points[i].y);
    }
}

int main() {
    int numPoints = 10;
    int minX = 0;
    int maxX = 100;
    int minY = 0;
    int maxY = 100;

    Point center = {50, 50};
    Point points[numPoints];

    generateRandomPoints(numPoints, minX, maxX, minY, maxY, points);
    sortPointsByDistance(numPoints, center, points);
    printSortedPoints(numPoints, points);

    return 0;
}