//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

typedef struct {
    int x;
    int y;
} Point;

void generateRandomPoints(int numPoints, Point points[]) {
    srand(time(NULL));
    for (int i = 0; i < numPoints; i++) {
        points[i].x = rand() % 1000;
        points[i].y = rand() % 1000;
    }
}

void quicksort(Point arr[], int left, int right) {
    int i = left, j = right;
    Point tmp;
    Point pivot = arr[(left + right) / 2];

    /* partition */
    while (i <= j) {
        while (arr[i].y < pivot.y)
            i++;
        while (arr[j].y > pivot.y)
            j--;
        if (i <= j) {
            tmp = arr[i];
            arr[i] = arr[j];
            arr[j] = tmp;
            i++;
            j--;
        }
    }

    /* recursion */
    if (left < j)
        quicksort(arr, left, j);
    if (i < right)
        quicksort(arr, i, right);
}

int main() {
    int numPoints = 100000;
    Point points[numPoints];

    generateRandomPoints(numPoints, points);
    quicksort(points, 0, numPoints - 1);

    return 0;
}