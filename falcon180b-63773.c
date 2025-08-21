//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LOCATIONS 100
#define MAX_ROUTE_LENGTH 20

typedef struct {
    char name[50];
    double latitude;
    double longitude;
} Location;

typedef struct {
    int length;
    Location *locations[MAX_LOCATIONS];
} Route;

void generateRandomLocation(Location *location) {
    location->latitude = (double)rand() / RAND_MAX * 180 - 90;
    location->longitude = (double)rand() / RAND_MAX * 360 - 180;
}

int main() {
    srand(time(NULL));

    Location locations[MAX_LOCATIONS];
    int numLocations = 0;

    while (numLocations < MAX_LOCATIONS) {
        generateRandomLocation(&locations[numLocations]);
        numLocations++;
    }

    printf("Enter starting location:\n");
    scanf("%s", locations[0].name);

    printf("Enter destination location:\n");
    scanf("%s", locations[1].name);

    Route route;
    route.length = 0;
    route.locations[0] = &locations[0];

    int i = 1;
    while (i < MAX_LOCATIONS && route.length < MAX_ROUTE_LENGTH) {
        int j = rand() % i;
        if (j == 0) {
            j = 1;
        }
        Location *currentLocation = &locations[j];
        Location *nextLocation = &locations[i];
        double distance = sqrt(pow(nextLocation->latitude - currentLocation->latitude, 2) + pow(nextLocation->longitude - currentLocation->longitude, 2));
        if (distance > 0) {
            printf("Drive %.2f km to %s\n", distance, nextLocation->name);
            route.locations[route.length++] = nextLocation;
        }
        i++;
    }

    printf("Total distance: %.2f km\n", route.length);

    return 0;
}