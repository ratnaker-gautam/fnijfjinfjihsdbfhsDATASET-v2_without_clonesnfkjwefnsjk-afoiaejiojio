//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_POINTS 5
#define MAX_DISTANCE 1000

struct Point {
    double x;
    double y;
};

double distance(struct Point p1, struct Point p2) {
    double dx = p2.x - p1.x;
    double dy = p2.y - p1.y;
    return sqrt(dx * dx + dy * dy);
}

int main() {
    srand(time(NULL));
    struct Point points[NUM_POINTS];
    for (int i = 0; i < NUM_POINTS; i++) {
        points[i].x = rand() % MAX_DISTANCE;
        points[i].y = rand() % MAX_DISTANCE;
    }

    int start = rand() % NUM_POINTS;
    int end = rand() % NUM_POINTS;

    double shortest_distance = MAX_DISTANCE;
    int shortest_path_index = -1;

    for (int i = 0; i < NUM_POINTS; i++) {
        if (i == start || i == end)
            continue;

        double distance_to_start = distance(points[start], points[i]);
        double distance_to_end = distance(points[end], points[i]);

        if (distance_to_start + distance_to_end < shortest_distance) {
            shortest_distance = distance_to_start + distance_to_end;
            shortest_path_index = i;
        }
    }

    printf("Shortest path from (%lf, %lf) to (%lf, %lf):\n", points[start].x, points[start].y, points[end].x, points[end].y);
    for (int i = shortest_path_index; i!= start && i!= end; i = (i + 1) % NUM_POINTS) {
        printf("(%lf, %lf) -> ", points[i].x, points[i].y);
    }
    printf("(%lf, %lf)\n", points[start].x, points[start].y);

    return 0;
}