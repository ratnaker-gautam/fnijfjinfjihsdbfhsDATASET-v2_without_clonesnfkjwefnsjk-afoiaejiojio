//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846
#define EARTH_RADIUS 6371.0

struct {
    double latitude;
    double longitude;
} current_location, destination;

void init() {
    srand(time(NULL));
    current_location.latitude = rand() % 180 - 90;
    current_location.longitude = rand() % 360 - 180;
    destination.latitude = rand() % 180 - 90;
    destination.longitude = rand() % 360 - 180;
}

double distance(double lat1, double lon1, double lat2, double lon2) {
    double dlat = lat2 - lat1;
    double dlon = lon2 - lon1;
    double a = sin(dlat / 2) * sin(dlat / 2) + cos(lat1) * cos(lat2) * sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    double r = EARTH_RADIUS * c;
    return r;
}

void navigate() {
    double bearing = atan2(destination.longitude - current_location.longitude, destination.latitude - current_location.latitude);
    double distance_remaining = distance(current_location.latitude, current_location.longitude, destination.latitude, destination.longitude);

    while (distance_remaining > 0.1) {
        double step = distance_remaining / 100.0;
        double new_latitude = current_location.latitude + step * cos(bearing);
        double new_longitude = current_location.longitude + step * sin(bearing);
        printf("Current location: %.2f°N %.2f°E\n", new_latitude, new_longitude);
        distance_remaining -= step;
    }

    printf("Arrived at destination: %.2f°N %.2f°E\n", destination.latitude, destination.longitude);
}

int main() {
    init();
    navigate();
    return 0;
}