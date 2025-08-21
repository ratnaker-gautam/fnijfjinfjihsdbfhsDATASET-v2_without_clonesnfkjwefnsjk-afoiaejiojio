//Falcon2-11B DATASET v1.0 Category: GPS Navigation Simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double latitude;
    double longitude;
} GPSCoordinate;

typedef struct {
    double heading;
    double speed;
} GPSState;

typedef struct {
    GPSCoordinate origin;
    GPSCoordinate destination;
    GPSState state;
} GPSNavigationSimulation;

GPSNavigationSimulation initializeSimulation(double latitude, double longitude, double heading, double speed) {
    GPSNavigationSimulation simulation;
    simulation.origin.latitude = latitude;
    simulation.origin.longitude = longitude;
    simulation.state.heading = heading;
    simulation.state.speed = speed;
    return simulation;
}

void printState(GPSNavigationSimulation simulation) {
    printf("Origin: Latitude: %.2f, Longitude: %.2f\n", simulation.origin.latitude, simulation.origin.longitude);
    printf("State: Heading: %.2f, Speed: %.2f\n", simulation.state.heading, simulation.state.speed);
}

void advanceSimulation(GPSNavigationSimulation simulation, double distance) {
    double newLatitude = simulation.origin.latitude + (distance * cos(simulation.state.heading * M_PI / 180));
    double newLongitude = simulation.origin.longitude + (distance * sin(simulation.state.heading * M_PI / 180));

    simulation.origin.latitude = newLatitude;
    simulation.origin.longitude = newLongitude;
}

int main() {
    GPSCoordinate origin = {38.0, -90.0};
    GPSCoordinate destination = {42.0, -70.0};
    GPSState state = {0.0, 50.0};

    GPSNavigationSimulation simulation = initializeSimulation(origin.latitude, origin.longitude, state.heading, state.speed);
    printf("Initial State:\n");
    printState(simulation);

    advanceSimulation(simulation, 10.0);
    printf("Simulation after 10 units:\n");
    printState(simulation);

    return 0;
}