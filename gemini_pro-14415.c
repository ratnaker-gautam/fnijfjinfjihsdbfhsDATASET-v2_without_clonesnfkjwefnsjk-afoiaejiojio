//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <time.h>

typedef struct {
    double lat;
    double lon;
    double alt;
} Location;

typedef struct {
    Location start;
    Location end;
    double speed;
    double bearing;
} Route;

typedef struct {
    Route route;
    double elapsedTime;
    double distanceToDestination;
    double estimatedTimeOfArrival;
} NavigationState;

void initializeNavigationState(NavigationState *state, Route route) {
    state->route = route;
    state->elapsedTime = 0.0;
    state->distanceToDestination = sqrt(pow(route.start.lat - route.end.lat, 2) + pow(route.start.lon - route.end.lon, 2));
    state->estimatedTimeOfArrival = state->distanceToDestination / state->route.speed;
}

void updateNavigationState(NavigationState *state, double deltaTime) {
    state->elapsedTime += deltaTime;
    double distanceTraveled = state->route.speed * deltaTime;
    state->distanceToDestination -= distanceTraveled;
    state->estimatedTimeOfArrival = state->distanceToDestination / state->route.speed;
}

void displayNavigationState(NavigationState state) {
    printf("Elapsed time: %f seconds\n", state.elapsedTime);
    printf("Distance to destination: %f kilometers\n", state.distanceToDestination);
    printf("Estimated time of arrival: %f seconds\n", state.estimatedTimeOfArrival);
}

int main() {
    // Define the route
    Route route = {
        .start = {.lat = 51.5074, .lon = -0.1278},
        .end = {.lat = 51.5208, .lon = -0.1025},
        .speed = 10.0, // kilometers per hour
        .bearing = 90.0, // degrees
    };

    // Initialize the navigation state
    NavigationState state;
    initializeNavigationState(&state, route);

    // Simulate the navigation until the destination is reached
    while (state.distanceToDestination > 0.0) {
        // Update the navigation state
        updateNavigationState(&state, 1.0);

        // Display the navigation state
        displayNavigationState(state);
    }

    return 0;
}