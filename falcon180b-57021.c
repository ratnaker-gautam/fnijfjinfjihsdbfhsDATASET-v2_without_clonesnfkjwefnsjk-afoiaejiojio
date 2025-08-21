//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define PI 3.14159265358979323846
#define EARTH_RADIUS 6371.01

// Function to calculate distance between two coordinates
double distance(double lat1, double lon1, double lat2, double lon2) {
    double dLat = lat2 - lat1;
    double dLon = lon2 - lon1;
    double a = sin(dLat / 2) * sin(dLat / 2) + cos(lat1) * cos(lat2) * sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    double distance = EARTH_RADIUS * c; // Distance in kilometers
    return distance;
}

// Function to convert degrees to radians
double deg2rad(double deg) {
    return deg * (PI / 180);
}

// Function to print current position
void print_position(double lat, double lon) {
    printf("Current position: %.6f degrees latitude, %.6f degrees longitude\n", lat, lon);
}

// Function to simulate GPS navigation
void gps_navigation() {
    double lat1 = 51.5074; // Starting coordinates
    double lon1 = -0.1278;
    double lat2 = 51.5079; // Destination coordinates
    double lon2 = -0.1283;

    double distance_traveled = 0;
    double distance_remaining = distance(lat1, lon1, lat2, lon2);

    while (distance_remaining > 0) {
        double speed = 5; // Speed in kilometers per hour
        double time_elapsed = speed / distance_remaining;
        double distance_elapsed = distance_remaining * time_elapsed;
        distance_traveled += distance_elapsed;
        distance_remaining -= distance_elapsed;

        double lat_elapsed = (lat2 - lat1) * distance_elapsed / distance(lat1, lon1, lat2, lon2);
        double lon_elapsed = (lon2 - lon1) * distance_elapsed / distance(lat1, lon1, lat2, lon2);

        lat1 += lat_elapsed;
        lon1 += lon_elapsed;

        print_position(lat1, lon1);
        printf("Distance traveled: %.2f kilometers\n", distance_traveled);
        printf("Distance remaining: %.2f kilometers\n", distance_remaining);
        printf("\n");

        sleep(1); // Sleep for 1 second to simulate real-time navigation
    }

    printf("Arrived at destination!\n");
}

int main() {
    srand(time(NULL)); // Seed random number generator with current time

    gps_navigation();

    return 0;
}