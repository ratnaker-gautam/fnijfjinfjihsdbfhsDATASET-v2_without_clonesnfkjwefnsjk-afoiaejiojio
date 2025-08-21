//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define N 10

typedef struct {
    int id;
    double x;
    double y;
} Point;

void init(Point *points) {
    for (int i = 0; i < N; i++) {
        points[i].id = i;
        points[i].x = rand() % 100;
        points[i].y = rand() % 100;
    }
}

void print_points(Point *points) {
    for (int i = 0; i < N; i++) {
        printf("Point %d: (%lf, %lf)\n", points[i].id, points[i].x, points[i].y);
    }
}

double distance(Point p1, Point p2) {
    double dx = p2.x - p1.x;
    double dy = p2.y - p1.y;
    return sqrt(dx * dx + dy * dy);
}

int main() {
    srand(time(NULL));

    Point points[N];
    init(points);
    print_points(points);

    int source = 0;
    int destination = 9;

    double shortest_distance = distance(points[source], points[destination]);

    for (int i = 1; i < N; i++) {
        for (int j = 0; j < N - i; j++) {
            int k = j + i;
            double d1 = distance(points[j], points[k]);
            double d2 = distance(points[k], points[j]);
            double d = (d1 < d2)? d1 : d2;
            if (d < shortest_distance) {
                shortest_distance = d;
            }
        }
    }

    printf("Shortest distance from %d to %d: %lf\n", source, destination, shortest_distance);

    return 0;
}