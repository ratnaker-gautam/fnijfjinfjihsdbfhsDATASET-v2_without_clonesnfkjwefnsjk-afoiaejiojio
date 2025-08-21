//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double x;
    double y;
} Point;

void swap(Point* a, Point* b) {
    Point temp = *a;
    *a = *b;
    *b = temp;
}

double distance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

int ccw(Point a, Point b, Point c) {
    double ab = distance(a, b);
    double bc = distance(b, c);
    double ca = distance(c, a);

    double area = 0.5 * ab * bc * sin(acos((pow(ab, 2) + pow(bc, 2) - pow(ca, 2)) / (2 * ab * bc)));

    if (area > 0) {
        return 1;
    } else if (area < 0) {
        return -1;
    } else {
        return 0;
    }
}

void grahamScan(Point points[], int n) {
    int i = 0;
    for (i = 0; i < n - 1; i++) {
        int j = i + 1;
        while (j < n && ccw(points[0], points[i], points[j]) < 0) {
            j++;
        }
        swap(&points[i], &points[j - 1]);
    }
}

void convexHull(Point points[], int n) {
    grahamScan(points, n);
    int i = 0;
    for (i = 0; i < n - 1; i++) {
        printf("(%lf,%lf) ", points[i].x, points[i].y);
    }
    printf("(%lf,%lf)\n", points[i].x, points[i].y);
}

int main() {
    int n;
    printf("Enter the number of points: ");
    scanf("%d", &n);

    Point points[n];

    printf("Enter the coordinates of the points:\n");
    for (int i = 0; i < n; i++) {
        scanf("%lf%lf", &points[i].x, &points[i].y);
    }

    convexHull(points, n);

    return 0;
}