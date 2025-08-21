//MISTRAL-7B DATASET v1.0 Category: Geometric algorithms ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <time.h>

#define N 10

typedef struct {
    double x, y, z;
} Point3D;

double euclidean_distance(Point3D p1, Point3D p2) {
    double dx = p1.x - p2.x;
    double dy = p1.y - p2.y;
    double dz = p1.z - p2.z;
    return sqrt(dx * dx + dy * dy + dz * dz);
}

bool compare_distances(const void *a, const void *b) {
    Point3D *p1 = (Point3D *)a;
    Point3D *p2 = (Point3D *)b;
    double d1 = euclidean_distance(*p1, *p1);
    double d2 = euclidean_distance(*p1, *p2);
    return d2 < d1;
}

int main() {
    srand(time(NULL));
    Point3D points[N];

    for (int i = 0; i < N; i++) {
        points[i].x = (double)rand() / RAND_MAX * 100.0;
        points[i].y = (double)rand() / RAND_MAX * 100.0;
        points[i].z = (double)rand() / RAND_MAX * 100.0;
    }

    double smallest_distance = euclidean_distance(points[0], points[1]);
    int closest_points_indices[2];

    qsort(points, N, sizeof(Point3D), compare_distances);

    for (int i = 0; i < N - 1; i++) {
        double current_distance = euclidean_distance(points[i], points[i + 1]);
        if (current_distance < smallest_distance) {
            smallest_distance = current_distance;
            closest_points_indices[0] = i;
            closest_points_indices[1] = i + 1;
        }
    }

    printf("The closest pair of points are %d and %d, with a distance of %.2f\n",
           closest_points_indices[0] + 1, closest_points_indices[1] + 1, smallest_distance);

    return 0;
}