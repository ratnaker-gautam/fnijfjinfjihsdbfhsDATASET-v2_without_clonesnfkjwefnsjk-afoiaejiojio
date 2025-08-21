//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 1000
#define MIN_SPEED 1
#define MAX_DISTANCE 10000
#define MIN_DISTANCE 1
#define MAX_HEADING 360
#define MIN_HEADING 0
#define MAX_TIME 86400
#define MIN_TIME 1

typedef struct {
    double x, y;
} Point;

typedef struct {
    Point start, end;
    double speed;
    double distance;
    double heading;
    time_t start_time;
    time_t end_time;
} Trip;

void generate_random_trip(Trip *trip) {
    Point start = {rand() % MAX_DISTANCE, rand() % MAX_DISTANCE};
    Point end = {rand() % MAX_DISTANCE, rand() % MAX_DISTANCE};
    trip->start = start;
    trip->end = end;
    trip->speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
    trip->distance = rand() % (MAX_DISTANCE - MIN_DISTANCE + 1) + MIN_DISTANCE;
    trip->heading = rand() % (MAX_HEADING - MIN_HEADING + 1) + MIN_HEADING;
    trip->start_time = rand() % (MAX_TIME - MIN_TIME + 1) + MIN_TIME;
    trip->end_time = trip->start_time + rand() % (MAX_TIME - MIN_TIME + 1) + MIN_TIME;
}

void print_trip(Trip *trip) {
    printf("Start: (%lf, %lf)\n", trip->start.x, trip->start.y);
    printf("End: (%lf, %lf)\n", trip->end.x, trip->end.y);
    printf("Speed: %lf\n", trip->speed);
    printf("Distance: %lf\n", trip->distance);
    printf("Heading: %lf\n", trip->heading);
    printf("Start time: %ld\n", trip->start_time);
    printf("End time: %ld\n", trip->end_time);
}

int main() {
    srand(time(NULL));
    Trip trip;
    generate_random_trip(&trip);
    print_trip(&trip);
    return 0;
}