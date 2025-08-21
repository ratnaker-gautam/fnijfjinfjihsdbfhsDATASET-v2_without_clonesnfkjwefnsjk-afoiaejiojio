//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#define MAX_POINTS 100
#define MAX_DISTANCE 100

typedef struct {
    int x;
    int y;
} Point;

int distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

void swap(Point* a, Point* b) {
    Point temp = *a;
    *a = *b;
    *b = temp;
}

void sort(Point arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (distance(arr[j], arr[j + 1]) > MAX_DISTANCE) {
                swap(&arr[j], &arr[j + 1]);
            }
        }
    }
}

int main() {
    int n;
    printf("Enter the number of points: ");
    scanf("%d", &n);

    Point arr[MAX_POINTS];

    for (int i = 0; i < n; i++) {
        printf("Enter the coordinates of point %d: ", i + 1);
        scanf("%d %d", &arr[i].x, &arr[i].y);
    }

    sort(arr, n);

    printf("Sorted points:\n");
    for (int i = 0; i < n; i++) {
        printf("(%d, %d)\n", arr[i].x, arr[i].y);
    }

    return 0;
}