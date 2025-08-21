//MISTRAL-7B DATASET v1.0 Category: Geometric algorithms ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double x, y;
} Point;

double euclidean_distance(Point p1, Point p2) {
    double dx = p1.x - p2.x, dy = p1.y - p2.y;
    return sqrt(dx * dx + dy * dy);
}

int find_nearest_neighbor(Point *points, int n, Point query, Point *nearest) {
    Point current = { query.x, query.y };
    double min_distance = INFINITY;
    int min_index = -1;

    for (int i = 0; i < n; ++i) {
        double distance = euclidean_distance(current, points[i]);
        if (distance < min_distance) {
            min_distance = distance;
            *nearest = points[i];
            min_index = i;
        }
    }

    if (min_index != -1) {
        current = points[min_index];
        // You can also copy the nearest point to the query point if you want to update it
    }

    return min_index;
}

int main() {
    const int n = 10;
    Point points[n];

    for (int i = 0; i < n; ++i) {
        points[i].x = (double) (rand() % 101) / 100.0;
        points[i].y = (double) (rand() % 101) / 100.0;
        printf("Point %d: (%lf, %lf)\n", i, points[i].x, points[i].y);
    }

    Point query = { 0.5, 0.5 };
    Point nearest;

    int index = find_nearest_neighbor(points, n, query, &nearest);

    printf("Nearest neighbor to (%lf, %lf): (%lf, %lf)\n",
           query.x, query.y, nearest.x, nearest.y);

    return 0;
}