//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LATITUDE_RANGE 90
#define LONGITUDE_RANGE 180
#define SPEED_LIMIT 100
#define MAX_ROADS 1000
#define MAX_INTERSECTIONS 1000

typedef struct {
    int id;
    double latitude;
    double longitude;
} Location;

typedef struct {
    int id;
    Location start;
    Location end;
} Road;

typedef struct {
    int id;
    Location location;
} Intersection;

Location generateRandomLocation() {
    Location location;
    location.latitude = rand() % LATITUDE_RANGE;
    location.longitude = rand() % LONGITUDE_RANGE;
    return location;
}

Road generateRandomRoad(int startId, int endId) {
    Road road;
    road.id = rand() % MAX_ROADS;
    road.start = generateRandomLocation();
    road.end = generateRandomLocation();
    return road;
}

Intersection generateRandomIntersection(int id) {
    Intersection intersection;
    intersection.id = id;
    intersection.location = generateRandomLocation();
    return intersection;
}

int main() {
    srand(time(NULL));

    Location currentLocation = generateRandomLocation();
    Location destination = generateRandomLocation();

    printf("Starting location: (%lf, %lf)\n", currentLocation.latitude, currentLocation.longitude);
    printf("Destination: (%lf, %lf)\n", destination.latitude, destination.longitude);

    return 0;
}