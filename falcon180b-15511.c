//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DESTINATIONS 5
#define MAX_GPS_LOCATIONS 100

typedef struct {
    double latitude;
    double longitude;
    time_t timestamp;
} GPSLocation;

typedef struct {
    char name[80];
    double latitude;
    double longitude;
} Destination;

void generateRandomGPSLocations(GPSLocation locations[], int numLocations) {
    srand(time(NULL));
    for (int i = 0; i < numLocations; i++) {
        locations[i].latitude = rand() % 180 - 90;
        locations[i].longitude = rand() % 360 - 180;
        locations[i].timestamp = time(NULL);
    }
}

void generateRandomDestinations(Destination destinations[], int numDestinations) {
    srand(time(NULL));
    for (int i = 0; i < numDestinations; i++) {
        sprintf(destinations[i].name, "Destination %d", i + 1);
        destinations[i].latitude = rand() % 180 - 90;
        destinations[i].longitude = rand() % 360 - 180;
    }
}

int main() {
    GPSLocation gpsLocations[MAX_GPS_LOCATIONS];
    Destination destinations[NUM_DESTINATIONS];

    generateRandomGPSLocations(gpsLocations, MAX_GPS_LOCATIONS);
    generateRandomDestinations(destinations, NUM_DESTINATIONS);

    int currentLocationIndex = 0;
    int currentDestinationIndex = 0;

    while (1) {
        printf("Current location: %.2f, %.2f\n", gpsLocations[currentLocationIndex].latitude, gpsLocations[currentLocationIndex].longitude);
        printf("Current destination: %s\n", destinations[currentDestinationIndex].name);

        char input[80];
        printf("Enter command (next/prev/quit): ");
        scanf("%s", input);

        if (strcmp(input, "next") == 0) {
            currentDestinationIndex = (currentDestinationIndex + 1) % NUM_DESTINATIONS;
        } else if (strcmp(input, "prev") == 0) {
            currentDestinationIndex = (currentDestinationIndex - 1 + NUM_DESTINATIONS) % NUM_DESTINATIONS;
        } else if (strcmp(input, "quit") == 0) {
            break;
        }
    }

    return 0;
}