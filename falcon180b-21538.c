//Falcon-180B DATASET v1.0 Category: Educational ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define MAX_POINTS 1000

typedef struct {
    double x;
    double y;
} Point;

double distance(Point p1, Point p2) {
    return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
}

void read_points(Point points[], int *n) {
    printf("Enter the number of points: ");
    scanf("%d", n);
    printf("Enter the coordinates of each point:\n");
    for (int i = 0; i < *n; i++) {
        scanf("%lf %lf", &points[i].x, &points[i].y);
    }
}

void hull(Point points[], int n, Point result[], int *m) {
    int i = 0, j = 1;
    result[0] = points[0];
    result[1] = points[1];
    for (int k = 2; k < n; k++) {
        while (distance(result[i], points[k]) > distance(result[j], points[k])) {
            i = j;
            j = (j + 1) % n;
        }
        result[i] = points[k];
    }
    *m = n;
}

void print_points(Point points[], int n) {
    printf("The convex hull consists of %d points:\n", n);
    for (int i = 0; i < n; i++) {
        printf("(%lf, %lf)\n", points[i].x, points[i].y);
    }
}

int main() {
    Point points[MAX_POINTS];
    int n, m;
    read_points(points, &n);
    hull(points, n, points, &m);
    print_points(points, m);
    return 0;
}