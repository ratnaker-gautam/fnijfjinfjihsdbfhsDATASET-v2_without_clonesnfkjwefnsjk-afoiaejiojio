//Falcon-180B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX 1000
#define EPS 0.0001

typedef struct {
    int id;
    double x, y;
} Point;

int randInt(int min, int max) {
    return rand() % (max - min + 1) + min;
}

double distance(Point p1, Point p2) {
    return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
}

void swap(Point *a, Point *b) {
    Point temp = *a;
    *a = *b;
    *b = temp;
}

void kMeans(Point data[], int n, int k, Point centers[]) {
    int i, j;
    int *count = (int *)malloc(k * sizeof(int));
    for (i = 0; i < k; i++) {
        centers[i].id = i;
        centers[i].x = randInt(0, MAX);
        centers[i].y = randInt(0, MAX);
        count[i] = 0;
    }

    for (i = 0; i < n; i++) {
        int minDist = MAX;
        int minIndex = -1;
        for (j = 0; j < k; j++) {
            int dist = distance(data[i], centers[j]);
            if (dist < minDist) {
                minDist = dist;
                minIndex = j;
            }
        }
        centers[minIndex].x += data[i].x;
        centers[minIndex].y += data[i].y;
        count[minIndex]++;
    }

    for (i = 0; i < k; i++) {
        centers[i].x /= count[i];
        centers[i].y /= count[i];
    }
}

int main() {
    int n, k;
    Point data[MAX], centers[MAX];

    printf("Enter the number of data points: ");
    scanf("%d", &n);

    printf("Enter the number of clusters: ");
    scanf("%d", &k);

    printf("Enter the data points:\n");
    for (int i = 0; i < n; i++) {
        data[i].id = i;
        scanf("%d %lf %lf", &data[i].id, &data[i].x, &data[i].y);
    }

    kMeans(data, n, k, centers);

    printf("Clusters:\n");
    for (int i = 0; i < k; i++) {
        printf("Cluster %d: (%lf, %lf)\n", centers[i].id, centers[i].x, centers[i].y);
    }

    return 0;
}