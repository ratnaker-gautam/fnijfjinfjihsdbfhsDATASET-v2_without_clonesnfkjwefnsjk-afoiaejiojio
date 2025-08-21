//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846
#define R 6371.0 // Earth's radius in km

// GPS coordinates in decimal degrees
struct coord {
    double lat;
    double lon;
};

// GPS module initialization
void gps_init() {
    printf("GPS Initializing...\n");
    printf("Latitude: %.6f\n", rand() % 180 - 90);
    printf("Longitude: %.6f\n", rand() % 360 - 180);
}

// GPS module update
void gps_update(double distance, double bearing) {
    struct coord current, destination;
    current.lat = rand() % 180 - 90;
    current.lon = rand() % 360 - 180;
    destination.lat = current.lat + (distance / R) * cos(bearing * PI / 180);
    destination.lon = current.lon + (distance / R) * sin(bearing * PI / 180);
    printf("Current Position: Latitude: %.6f, Longitude: %.6f\n", current.lat, current.lon);
    printf("Destination: Latitude: %.6f, Longitude: %.6f\n", destination.lat, destination.lon);
}

// GPS module shutdown
void gps_shutdown() {
    printf("GPS Shutting down...\n");
}

// Main program
int main() {
    srand(time(NULL));
    gps_init();
    while(1) {
        printf("Enter distance to travel (in km): ");
        double distance = rand() % 1001; // Random distance between 0 and 1000 km
        printf("Enter bearing (in degrees): ");
        double bearing = rand() % 361; // Random bearing between 0 and 360 degrees
        gps_update(distance, bearing);
        sleep(1);
    }
    gps_shutdown();
    return 0;
}