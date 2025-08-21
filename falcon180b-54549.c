//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>

typedef struct {
    double lat;
    double lon;
} location;

typedef struct {
    location start;
    location end;
    int distance;
    int time;
} route;

void init_loc(location *loc) {
    loc->lat = rand() % 90 - 45;
    loc->lon = rand() % 180 - 90;
}

int calculate_distance(location start, location end) {
    double dlat = end.lat - start.lat;
    double dlon = end.lon - start.lon;
    double a = sin(dlat / 2) * sin(dlat / 2) + cos(start.lat) * cos(end.lat) * sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return (int)(6371 * c);
}

int calculate_time(int distance, int speed) {
    return distance / speed;
}

void print_loc(location loc) {
    printf("%.2f, %.2f\n", loc.lat, loc.lon);
}

void print_route(route route) {
    printf("Start: ");
    print_loc(route.start);
    printf("End: ");
    print_loc(route.end);
    printf("Distance: %d km\n", route.distance);
    printf("Time: %d minutes\n", route.time);
}

int main() {
    srand(time(0));
    location start, end;
    init_loc(&start);
    init_loc(&end);
    int distance = calculate_distance(start, end);
    int speed = 60; // km/h
    int time = calculate_time(distance, speed);
    route route = {start, end, distance, time};
    print_route(route);
    return 0;
}