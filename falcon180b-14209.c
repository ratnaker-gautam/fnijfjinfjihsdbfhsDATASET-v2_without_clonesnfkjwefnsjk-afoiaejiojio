//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define PI 3.14159
#define EARTH_RADIUS 6371.01

typedef struct {
    double lat;
    double lon;
    double alt;
} Location;

typedef struct {
    Location location;
    double heading;
    double speed;
} Drone;

void init_location(Location *loc, double lat, double lon) {
    loc->lat = lat;
    loc->lon = lon;
    loc->alt = 0;
}

void init_drone(Drone *drone, Location *loc, double heading, double speed) {
    init_location(loc, 0, 0);
    drone->location = *loc;
    drone->heading = heading;
    drone->speed = speed;
}

void move_drone(Drone *drone, double dt) {
    double dlat = drone->speed * cos(drone->heading) * dt;
    double dlon = drone->speed * sin(drone->heading) * dt;
    drone->location.lat += dlat;
    drone->location.lon += dlon;
}

double distance(Location a, Location b) {
    double dlat = b.lat - a.lat;
    double dlon = b.lon - a.lon;
    return sqrt(pow(dlat, 2) + pow(dlon, 2)) * EARTH_RADIUS;
}

void print_location(Location loc) {
    printf("Latitude: %.6f\n", loc.lat);
    printf("Longitude: %.6f\n", loc.lon);
    printf("Altitude: %.6f\n", loc.alt);
}

void print_drone(Drone drone) {
    printf("Location:\n");
    print_location(drone.location);
    printf("Heading: %.6f\n", drone.heading);
    printf("Speed: %.6f\n", drone.speed);
}

int main() {
    Location home;
    init_location(&home, 37.7749, -122.4194);

    Drone drone;
    init_drone(&drone, &home, 0, 0);

    double dt = 1;
    while (1) {
        move_drone(&drone, dt);
        printf("Current location:\n");
        print_drone(drone);
        printf("Distance from home: %.6f km\n", distance(drone.location, home));
        printf("\n");
        fflush(stdout);
        usleep(1000000 * dt);
    }

    return 0;
}