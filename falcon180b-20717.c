//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846
#define EARTH_RADIUS 6371.009

struct point {
    double latitude;
    double longitude;
};

double deg2rad(double deg) {
    return deg * (PI / 180);
}

double distance(struct point p1, struct point p2) {
    double dlat = deg2rad(p2.latitude - p1.latitude);
    double dlon = deg2rad(p2.longitude - p1.longitude);
    double a = sin(dlat / 2) * sin(dlat / 2) + cos(deg2rad(p1.latitude)) * cos(deg2rad(p2.latitude)) * sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return EARTH_RADIUS * c;
}

void simulate_gps_navigation(struct point origin, struct point destination) {
    srand(time(NULL));
    int steps = rand() % 100 + 1;
    double step_size = distance(origin, destination) / steps;
    struct point current_position = origin;
    printf("Starting GPS navigation from (%f, %f)\n", origin.latitude, origin.longitude);

    for (int i = 0; i < steps; i++) {
        double bearing = rand() % 360;
        double distance_to_go = step_size;
        while (distance_to_go > 0.1) {
            double dx = cos(deg2rad(bearing)) * distance_to_go;
            double dy = sin(deg2rad(bearing)) * distance_to_go;
            current_position.latitude += dx / EARTH_RADIUS;
            current_position.longitude += dy / (EARTH_RADIUS * cos(deg2rad(current_position.latitude)));
            distance_to_go -= dx + dy;
        }
        printf("Current position: (%f, %f)\n", current_position.latitude, current_position.longitude);
    }

    printf("Arrived at destination: (%f, %f)\n", destination.latitude, destination.longitude);
}

int main() {
    struct point origin = {37.774929, -122.419416};
    struct point destination = {40.712776, -74.005974};

    simulate_gps_navigation(origin, destination);

    return 0;
}