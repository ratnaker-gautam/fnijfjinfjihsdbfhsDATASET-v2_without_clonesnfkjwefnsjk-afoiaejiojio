//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LOCATIONS 100
#define EARTH_RADIUS 6371.0 // Radius of Earth in kilometers

typedef struct {
    char name[50];
    double latitude;
    double longitude;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int count;
} LocationList;

void initializeLocations(LocationList *list) {
    list->count = 0;
}

void addLocation(LocationList *list, const char *name, double lat, double lon) {
    if (list->count < MAX_LOCATIONS) {
        strncpy(list->locations[list->count].name, name, sizeof(list->locations[list->count].name));
        list->locations[list->count].latitude = lat;
        list->locations[list->count].longitude = lon;
        list->count++;
    } else {
        printf("Location list is full!\n");
    }
}

double toRadians(double degree) {
    return degree * M_PI / 180.0;
}

double haversineDistance(double lat1, double lon1, double lat2, double lon2) {
    double dLat = toRadians(lat2 - lat1);
    double dLon = toRadians(lon2 - lon1);
    
    lat1 = toRadians(lat1);
    lat2 = toRadians(lat2);

    double a = sin(dLat/2) * sin(dLat/2) +
               cos(lat1) * cos(lat2) *
               sin(dLon/2) * sin(dLon/2);
    double c = 2 * atan2(sqrt(a), sqrt(1-a));

    return EARTH_RADIUS * c; // Distance in kilometers
}

void findNearestLocation(LocationList *list, double lat, double lon) {
    if (list->count == 0) {
        printf("No locations available.\n");
        return;
    }
    
    double minDistance = INFINITY;
    int nearestIndex = -1;

    for (int i = 0; i < list->count; i++) {
        double distance = haversineDistance(lat, lon, list->locations[i].latitude, list->locations[i].longitude);
        if (distance < minDistance) {
            minDistance = distance;
            nearestIndex = i;
        }
    }

    printf("The nearest location is: %s, %f km away.\n", list->locations[nearestIndex].name, minDistance);
}

void displayLocations(LocationList *list) {
    printf("Locations available:\n");
    for (int i = 0; i < list->count; i++) {
        printf("%d: %s (Lat: %.6f, Lon: %.6f)\n", i + 1, list->locations[i].name, list->locations[i].latitude, list->locations[i].longitude);
    }
}

int main() {
    LocationList myLocations;
    initializeLocations(&myLocations);

    // Add some example locations
    addLocation(&myLocations, "Central Park", 40.785091, -73.968285);
    addLocation(&myLocations, "Statue of Liberty", 40.689247, -74.044502);
    addLocation(&myLocations, "Eiffel Tower", 48.858844, 2.294351);
    addLocation(&myLocations, "Colosseum", 41.890251, 12.492373);
    addLocation(&myLocations, "Sydney Opera House", -33.857197, 151.215140);

    char command[20];
    double latitude, longitude;

    while (1) {
        printf("\nCommands: 'near', 'list', 'exit'. What do you want to do? ");
        scanf("%s", command);

        if (strcmp(command, "near") == 0) {
            printf("Enter your current latitude: ");
            scanf("%lf", &latitude);
            printf("Enter your current longitude: ");
            scanf("%lf", &longitude);
            findNearestLocation(&myLocations, latitude, longitude);
        } else if (strcmp(command, "list") == 0) {
            displayLocations(&myLocations);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the GPS Navigation Simulation. Safe travels!\n");
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }
    }

    return 0;
}