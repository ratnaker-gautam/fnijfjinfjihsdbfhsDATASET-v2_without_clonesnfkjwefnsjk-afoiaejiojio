//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846
#define MAX_POINTS 10000
#define DIM 2

typedef struct {
    double x;
    double y;
} Point;

void rand_point(Point *p) {
    p->x = rand() % 1000 / 1000.0;
    p->y = rand() % 1000 / 1000.0;
}

void print_point(const Point *p) {
    printf("(%lf, %lf)\n", p->x, p->y);
}

double distance(const Point *a, const Point *b) {
    return sqrt(pow(a->x - b->x, 2) + pow(a->y - b->y, 2));
}

void closest_pair(Point points[], int n, double *min_dist) {
    double min_dist_sq = 1e300;
    int i, j;

    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            double dist_sq = distance(&points[i], &points[j]);
            if (dist_sq < min_dist_sq) {
                min_dist_sq = dist_sq;
            }
        }
    }

    *min_dist = sqrt(min_dist_sq);
}

int main() {
    srand(time(NULL));

    Point points[MAX_POINTS];
    int n = 0;

    while (n < MAX_POINTS) {
        rand_point(&points[n]);
        n++;
    }

    double min_dist;
    closest_pair(points, n, &min_dist);

    printf("Closest pair distance: %lf\n", min_dist);

    return 0;
}