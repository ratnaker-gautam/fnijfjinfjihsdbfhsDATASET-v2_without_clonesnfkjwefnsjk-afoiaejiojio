//Falcon-180B DATASET v1.0 Category: Geometric algorithms ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define N 1000
#define MAX_DIST 10000

struct point {
    int x;
    int y;
};

struct line {
    struct point p1;
    struct point p2;
    int distance;
};

void generate_points(struct point points[], int n) {
    for (int i = 0; i < n; i++) {
        points[i].x = rand() % 1000;
        points[i].y = rand() % 1000;
    }
}

int euclidean_distance(struct point p1, struct point p2) {
    int x_diff = p1.x - p2.x;
    int y_diff = p1.y - p2.y;
    return sqrt(x_diff * x_diff + y_diff * y_diff);
}

void find_closest_pair(struct point points[], int n, struct line *closest_pair) {
    int min_distance = MAX_DIST;
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            int distance = euclidean_distance(points[i], points[j]);
            if (distance < min_distance) {
                min_distance = distance;
                closest_pair->p1 = points[i];
                closest_pair->p2 = points[j];
                closest_pair->distance = min_distance;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    struct point points[N];
    generate_points(points, N);
    struct line closest_pair;
    find_closest_pair(points, N, &closest_pair);
    printf("The closest pair of points are (%d, %d) and (%d, %d) with a distance of %d.\n", closest_pair.p1.x, closest_pair.p1.y, closest_pair.p2.x, closest_pair.p2.y, closest_pair.distance);
    return 0;
}