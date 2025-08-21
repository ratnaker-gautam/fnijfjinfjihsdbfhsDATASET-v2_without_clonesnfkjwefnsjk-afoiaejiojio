//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846
#define EARTH_RADIUS 6371.0
#define DEG_TO_RAD 0.01745329251994329576923690768489
#define MAX_POINTS 500

typedef struct {
    double lat;
    double lon;
    int index;
} Point;

void rand_point(Point *p) {
    p->lat = (double)rand() / RAND_MAX * 180 - 90;
    p->lon = (double)rand() / RAND_MAX * 360 - 180;
    p->index = rand() % MAX_POINTS;
}

double distance(Point a, Point b) {
    double dlat = a.lat - b.lat;
    double dlon = a.lon - b.lon;
    return sqrt(pow(dlat, 2) + pow(dlon, 2) * cos(DEG_TO_RAD * a.lat));
}

double haversine(Point a, Point b) {
    double d = distance(a, b);
    double R = EARTH_RADIUS;
    return 2 * R * atan2(sqrt(pow(d / 2, 2) + pow(R / 2, 2)), sqrt(pow(d / 2, 2) + pow(R / 2, 2) * cos(DEG_TO_RAD * a.lat)));
}

int main() {
    srand(time(NULL));
    Point points[MAX_POINTS];
    int num_points = 0;

    for (int i = 0; i < MAX_POINTS; i++) {
        Point p;
        rand_point(&p);
        points[i] = p;
        num_points++;
    }

    int start_index = rand() % num_points;
    int end_index = rand() % num_points;

    double total_distance = 0;
    for (int i = start_index; i!= end_index; i = (i + 1) % num_points) {
        total_distance += haversine(points[i], points[(i + 1) % num_points]);
    }

    printf("Total distance: %.2f km\n", total_distance / 1000);

    return 0;
}