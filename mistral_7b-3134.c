//MISTRAL-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846
#define DEG_TO_RAD (PI/180.0)
#define RAD_TO_DEG (180.0/PI)

typedef struct {
    double latitude;
    double longitude;
} Location;

typedef struct {
    double speed;
    double course;
} Vehicle;

typedef struct {
    Location location;
    Vehicle vehicle;
    double heading;
    double distance_traveled;
} GPS;

void initialize_gps(GPS *gps) {
    gps->location.latitude = 0.0;
    gps->location.longitude = 0.0;
    gps->vehicle.speed = 0.0;
    gps->vehicle.course = 0.0;
    gps->heading = 0.0;
    gps->distance_traveled = 0.0;
}

void update_location(GPS *gps) {
    double dlat = gps->vehicle.speed * sin(gps->vehicle.course * DEG_TO_RAD) * DEG_TO_RAD;
    double dlon = gps->vehicle.speed * cos(gps->vehicle.course * DEG_TO_RAD) * DEG_TO_RAD;

    gps->location.latitude += dlat;
    gps->location.longitude += dlon;

    gps->distance_traveled += gps->vehicle.speed;
}

void print_location(Location location) {
    printf("Latitude: %.6f, Longitude: %.6f\n", location.latitude, location.longitude);
}

void print_gps(GPS gps) {
    printf("Location: ");
    print_location(gps.location);
    printf("Vehicle: Speed: %.2f km/h, Course: %.2f degrees\n", gps.vehicle.speed * 3.6, gps.vehicle.course);
    printf("Heading: %.2f degrees, Distance Traveled: %.2f km\n", gps.heading * RAD_TO_DEG, gps.distance_traveled / 1000.0);
}

int main() {
    srand(time(NULL));

    GPS gps;
    initialize_gps(&gps);

    for (int i = 0; i < 10; i++) {
        gps.vehicle.speed = rand() % 60 + 1; // Random speed between 1 and 60 km/h
        gps.vehicle.course = rand() % 360; // Random course between 0 and 359.999999 degrees

        update_location(&gps);

        printf("\nIteration %d:\n", i+1);
        print_gps(gps);
    }

    return 0;
}