//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Define the Earth's radius in kilometers
#define EARTH_RADIUS 6371.0

struct point {
    double latitude;
    double longitude;
};

struct point current_location;
struct point destination;

// Function to calculate the Haversine distance between two points on a sphere
double haversine_distance(double lat1, double lon1, double lat2, double lon2) {
    double dlat = lat2 - lat1;
    double dlon = lon2 - lon1;

    double a = sin(dlat / 2) * sin(dlat / 2) + cos(lat1) * cos(lat2) * sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    double distance = EARTH_RADIUS * c;

    return distance;
}

void update_current_location(double latitude, double longitude) {
    current_location.latitude = latitude;
    current_location.longitude = longitude;
}

void set_destination(double latitude, double longitude) {
    destination.latitude = latitude;
    destination.longitude = longitude;
}

int main() {
    srand(time(NULL));

    // Set initial location
    update_current_location(37.7749, -122.4194);

    // Set destination
    set_destination(40.7128, -74.0060);

    while (1) {
        printf("Current location: %.4f, %.4f\n", current_location.latitude, current_location.longitude);
        printf("Destination: %.4f, %.4f\n", destination.latitude, destination.longitude);
        printf("Distance to destination: %.4f km\n", haversine_distance(current_location.latitude, current_location.longitude, destination.latitude, destination.longitude));
        printf("\n");

        double dx = (destination.longitude - current_location.longitude) * cos(current_location.latitude);
        double dy = (destination.latitude - current_location.latitude);
        double distance = sqrt(dx * dx + dy * dy);
        double bearing = atan2(dx, dy);

        printf("Bearing to destination: %.4f degrees\n", bearing * 180 / M_PI);

        if (distance < 1) {
            printf("Arrived at destination!\n");
            break;
        }

        double speed = rand() % 101;
        double time = distance / speed;
        double new_latitude = current_location.latitude + (bearing * speed * time / EARTH_RADIUS) * cos(current_location.latitude);
        double new_longitude = current_location.longitude + (bearing * speed * time / EARTH_RADIUS) * sin(current_location.latitude);

        update_current_location(new_latitude, new_longitude);

        sleep(1);
    }

    return 0;
}