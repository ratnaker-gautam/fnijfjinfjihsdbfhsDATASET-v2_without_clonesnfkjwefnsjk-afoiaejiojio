//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    double latitude;
    double longitude;
} Coordinate;

typedef struct {
    Coordinate current;
    Coordinate destination;
} Route;

typedef struct {
    Route routes[100];
    int numRoutes;
} GPS;

GPS gps;

void initGPS() {
    gps.numRoutes = 0;
}

void addRoute(Coordinate current, Coordinate destination) {
    gps.routes[gps.numRoutes].current = current;
    gps.routes[gps.numRoutes].destination = destination;
    gps.numRoutes++;
}

void navigate(Route route) {
    printf("Navigating from (%f, %f) to (%f, %f)\n", route.current.latitude, route.current.longitude, route.destination.latitude, route.destination.longitude);
    // Simulate navigation by calculating the distance and time required to reach the destination
    double distance = sqrt(pow(route.destination.latitude - route.current.latitude, 2) + pow(route.destination.longitude - route.current.longitude, 2));
    double time = distance / 60; // Assume a speed of 60 km/h
    printf("Distance: %.2f km\n", distance);
    printf("Estimated time of arrival: %.2f hours\n", time);
    // Simulate turn-by-turn directions
    int numTurns = rand() % 10; // Generate a random number of turns
    for (int i = 0; i < numTurns; i++) {
        int turnDirection = rand() % 2; // Generate a random turn direction (0 = left, 1 = right)
        printf("%s turn at the next intersection\n", turnDirection ? "Right" : "Left");
    }
}

int main() {
    initGPS();
    // Add some sample routes
    Coordinate current1 = {37.7749, -122.4194};
    Coordinate destination1 = {37.8720, -122.2600};
    addRoute(current1, destination1);
    Coordinate current2 = {37.4224, -122.0841};
    Coordinate destination2 = {37.7749, -122.4194};
    addRoute(current2, destination2);
    // Navigate along the first route
    navigate(gps.routes[0]);
    return 0;
}