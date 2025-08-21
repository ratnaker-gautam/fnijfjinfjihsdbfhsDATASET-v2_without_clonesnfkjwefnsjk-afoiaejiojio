//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846

// Define the latitude and longitude of the starting point
#define START_LAT 37.774929
#define START_LON -122.419416

// Define the latitude and longitude of the destination point
#define DEST_LAT 40.712776
#define DEST_LON -74.005974

// Define the radius of the Earth in kilometers
#define EARTH_RADIUS 6371

struct point {
    double lat;
    double lon;
};

double distance(struct point p1, struct point p2) {
    double dlat = p2.lat - p1.lat;
    double dlon = p2.lon - p1.lon;

    double a = sin(dlat / 2) * sin(dlat / 2) + cos(p1.lat) * cos(p2.lat) * sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    return EARTH_RADIUS * c;
}

void main() {
    struct point current_pos = {START_LAT, START_LON};
    struct point dest_pos = {DEST_LAT, DEST_LON};

    double distance_traveled = 0;
    double total_distance = distance(current_pos, dest_pos);

    srand(time(NULL));

    int direction = rand() % 2; // 0 for north, 1 for east
    double step_size = total_distance / 100; // Move 1% of the total distance per step

    while (distance_traveled < total_distance) {
        if (direction == 0) { // Moving north
            current_pos.lat += step_size;
        } else { // Moving east
            current_pos.lon += step_size;
        }

        printf("Current position: %.6f, %.6f\n", current_pos.lat, current_pos.lon);
        distance_traveled += step_size;

        if (distance_traveled >= total_distance) {
            printf("Arrived at destination!\n");
            break;
        }

        int next_direction = rand() % 2;
        if (next_direction!= direction) { // Change direction
            direction = next_direction;
            step_size = total_distance / 100; // Reset step size
        }
    }
}