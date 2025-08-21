//Falcon-180B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX 1000

typedef struct {
    int id;
    float x, y;
} Point;

void swap(Point* a, Point* b) {
    Point temp = *a;
    *a = *b;
    *b = temp;
}

float distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

int partition(Point arr[], int low, int high, int k) {
    Point pivot = arr[high];
    int i = low - 1;

    for (int j = low; j <= high - 1; j++) {
        if (distance(arr[j], pivot) <= k) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

void quickSort(Point arr[], int low, int high, int k) {
    if (low < high) {
        int pi = partition(arr, low, high, k);
        quickSort(arr, low, pi - 1, k);
        quickSort(arr, pi + 1, high, k);
    }
}

int main() {
    int n, k;
    scanf("%d %d", &n, &k);

    Point arr[MAX];

    for (int i = 0; i < n; i++) {
        scanf("%d %f %f", &arr[i].id, &arr[i].x, &arr[i].y);
    }

    quickSort(arr, 0, n - 1, k);

    printf("Clustered Data:\n");
    for (int i = 0; i < n; i++) {
        printf("%d (%f, %f)\n", arr[i].id, arr[i].x, arr[i].y);
    }

    return 0;
}