//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

struct point {
    double lat;
    double lon;
};

struct point earth = {0, 0};
struct point car = {0, 0};
struct point destination = {0, 0};

void init() {
    printf("Initializing GPS system...\n");
    earth.lat = 40.7128;
    earth.lon = -74.0060;
    car.lat = 40.7128;
    car.lon = -74.0060;
    destination.lat = 40.7128;
    destination.lon = -74.0060;
}

void calculate_distance() {
    double dlat = destination.lat - car.lat;
    double dlon = destination.lon - car.lon;
    double a = sin(dlat / 2) * sin(dlat / 2) + cos(car.lat) * cos(destination.lat) * sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    double distance = 6371 * c; // Earth's radius in km
    printf("The distance between the car and the destination is %.2f km.\n", distance);
}

void navigate() {
    printf("Navigating to destination...\n");
    car.lat += 0.0001; // Simulate car movement
    car.lon += 0.0001;
    if (car.lat == destination.lat && car.lon == destination.lon) {
        printf("You have reached your destination!\n");
    } else {
        calculate_distance();
    }
}

int main() {
    init();
    navigate();
    return 0;
}