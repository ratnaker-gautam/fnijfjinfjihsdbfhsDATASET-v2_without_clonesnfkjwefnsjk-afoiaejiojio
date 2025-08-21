//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846

typedef struct {
    double lat, lon, alt;
} Coord;

typedef struct {
    Coord pos;
    Coord vel;
    Coord acc;
} Vehicle;

typedef enum {
    STOPPED,
    MOVING
} State;

Vehicle vehicle;
State state;
double time_step;
double dt;

void init_vehicle() {
    vehicle.pos.lat = 37.774929;
    vehicle.pos.lon = -122.419416;
    vehicle.pos.alt = 0;
    vehicle.vel.lat = 0;
    vehicle.vel.lon = 0;
    vehicle.vel.alt = 0;
    vehicle.acc.lat = 0;
    vehicle.acc.lon = 0;
    vehicle.acc.alt = 0;
    state = STOPPED;
    time_step = 0.1;
    dt = time_step;
}

void update_vehicle() {
    if (state == MOVING) {
        vehicle.pos.lat += vehicle.vel.lat * dt + 0.5 * vehicle.acc.lat * dt * dt;
        vehicle.pos.lon += vehicle.vel.lon * dt + 0.5 * vehicle.acc.lon * dt * dt;
        vehicle.pos.alt += vehicle.vel.alt * dt + 0.5 * vehicle.acc.alt * dt * dt;
    }
}

void gps_simulation() {
    int i, j;
    Coord pos;

    srand(time(NULL));

    for (i = 0; i < 100; i++) {
        for (j = 0; j < 100; j++) {
            pos.lat = rand() % 180 - 90;
            pos.lon = rand() % 360 - 180;
            pos.alt = rand() % 1000;

            printf("GPS Coordinates: Latitude: %.2f, Longitude: %.2f, Altitude: %.2f\n", pos.lat, pos.lon, pos.alt);
        }
    }
}

int main() {
    init_vehicle();
    gps_simulation();

    return 0;
}