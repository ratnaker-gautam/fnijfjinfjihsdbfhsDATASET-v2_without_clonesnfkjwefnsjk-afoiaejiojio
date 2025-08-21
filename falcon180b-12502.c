//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_POINTS 100
#define EARTH_RADIUS 6371.0

typedef struct {
    double lat;
    double lon;
    int index;
} Point;

void init_points(Point points[], int num_points) {
    for(int i=0; i<num_points; i++) {
        points[i].lat = rand() % 90 - 45;
        points[i].lon = rand() % 180 - 90;
        points[i].index = i;
    }
}

double distance(double lat1, double lon1, double lat2, double lon2) {
    double dlat = lat2 - lat1;
    double dlon = lon2 - lon1;
    double a = sin(dlat/2) * sin(dlat/2) + cos(lat1) * cos(lat2) * sin(dlon/2) * sin(dlon/2);
    double c = 2 * atan2(sqrt(a), sqrt(1-a));
    return EARTH_RADIUS * c;
}

int compare_distances(const void *a, const void *b) {
    Point *p1 = (Point *)a;
    Point *p2 = (Point *)b;
    double d1 = distance(p1->lat, p1->lon, p2->lat, p2->lon);
    double d2 = distance(p2->lat, p2->lon, p1->lat, p1->lon);
    if(d1 < d2) return -1;
    else if(d1 > d2) return 1;
    else return 0;
}

void print_route(Point route[], int num_points) {
    for(int i=0; i<num_points; i++) {
        printf("Go to point %d\n", route[i].index + 1);
    }
}

int main() {
    srand(time(NULL));
    Point points[MAX_POINTS];
    int num_points = rand() % MAX_POINTS + 2;
    init_points(points, num_points);

    qsort(points, num_points, sizeof(Point), compare_distances);

    Point route[num_points];
    for(int i=0; i<num_points; i++) {
        route[i] = points[i];
    }

    print_route(route, num_points);

    return 0;
}