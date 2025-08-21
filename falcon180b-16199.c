//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX 1000

struct point {
    int x;
    int y;
};

struct line {
    struct point a;
    struct point b;
};

void read_points(struct point points[], int n) {
    int i;
    for (i = 0; i < n; i++) {
        printf("Enter the coordinates of point %d: ", i + 1);
        scanf("%d %d", &points[i].x, &points[i].y);
    }
}

void print_points(struct point points[], int n) {
    int i;
    for (i = 0; i < n; i++) {
        printf("(%d, %d)\n", points[i].x, points[i].y);
    }
}

void calculate_distance(struct point p1, struct point p2, double *distance) {
    *distance = sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

void find_closest_pair(struct point points[], int n, double *distance) {
    int i, j;
    double min_distance = MAX;

    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            calculate_distance(points[i], points[j], distance);
            if (*distance < min_distance) {
                min_distance = *distance;
            }
        }
    }

    printf("The closest pair of points are (%d, %d) and (%d, %d) with a distance of %.2f\n",
           points[0].x, points[0].y, points[1].x, points[1].y, min_distance);
}

int main() {
    int n;
    printf("Enter the number of points: ");
    scanf("%d", &n);

    if (n < 2 || n > MAX) {
        printf("Invalid number of points.\n");
        return 1;
    }

    struct point points[n];
    read_points(points, n);

    double distance;
    find_closest_pair(points, n, &distance);

    return 0;
}