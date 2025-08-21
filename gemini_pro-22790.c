//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double latitude;
    double longitude;
} Coordinates;

typedef struct {
    Coordinates currentPosition;
    Coordinates destination;
    double speed;
    double heading;
} NavigationData;

void initializeNavigationData(NavigationData *navData) {
    navData->currentPosition.latitude = 37.774929;
    navData->currentPosition.longitude = -122.419416;
    navData->destination.latitude = 37.786882;
    navData->destination.longitude = -122.406417;
    navData->speed = 50.0;
    navData->heading = 0.0;
}

void updateNavigationData(NavigationData *navData) {
    double distanceToDestination = sqrt(pow(navData->destination.latitude - navData->currentPosition.latitude, 2) + pow(navData->destination.longitude - navData->currentPosition.longitude, 2));
    double timeToDestination = distanceToDestination / navData->speed;
    double deltaLatitude = (navData->destination.latitude - navData->currentPosition.latitude) / timeToDestination;
    double deltaLongitude = (navData->destination.longitude - navData->currentPosition.longitude) / timeToDestination;
    navData->currentPosition.latitude += deltaLatitude;
    navData->currentPosition.longitude += deltaLongitude;
    navData->heading = atan2(navData->destination.latitude - navData->currentPosition.latitude, navData->destination.longitude - navData->currentPosition.longitude) * 180.0 / PI;
}

void displayNavigationData(NavigationData *navData) {
    printf("Current position: latitude = %.6f, longitude = %.6f\n", navData->currentPosition.latitude, navData->currentPosition.longitude);
    printf("Destination: latitude = %.6f, longitude = %.6f\n", navData->destination.latitude, navData->destination.longitude);
    printf("Speed: %.1f mph\n", navData->speed);
    printf("Heading: %.1f degrees\n", navData->heading);
}

int main() {
    NavigationData navData;
    initializeNavigationData(&navData);
    while (1) {
        updateNavigationData(&navData);
        displayNavigationData(&navData);
        if (fabs(navData.currentPosition.latitude - navData.destination.latitude) < 0.0001 && fabs(navData.currentPosition.longitude - navData.destination.longitude) < 0.0001) {
            break;
        }
    }
    printf("Destination reached!\n");
    return 0;
}