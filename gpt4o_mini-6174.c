//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LOCATIONS 100
#define EARTH_RADIUS 6371.0 // Earth radius in kilometers

typedef struct {
    char name[30];
    double latitude;
    double longitude;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int count;
} LocationList;

void addLocation(LocationList *list, const char *name, double lat, double lon) {
    if (list->count >= MAX_LOCATIONS) {
        printf("Location list is full!\n");
        return;
    }
    strncpy(list->locations[list->count].name, name, sizeof(list->locations[list->count].name) - 1);
    list->locations[list->count].latitude = lat;
    list->locations[list->count].longitude = lon;
    list->count++;
}

double toRadians(double degree) {
    return degree * M_PI / 180.0;
}

double calculateDistance(double lat1, double lon1, double lat2, double lon2) {
    double dLat = toRadians(lat2 - lat1);
    double dLon = toRadians(lon2 - lon1);
    
    lat1 = toRadians(lat1);
    lat2 = toRadians(lat2);

    double a = sin(dLat / 2) * sin(dLat / 2) +
               cos(lat1) * cos(lat2) *
               sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    return EARTH_RADIUS * c;
}

Location* findClosestLocation(LocationList *list, double lat, double lon) {
    Location *closest_location = NULL;
    double min_distance = INFINITY;

    for (int i = 0; i < list->count; i++) {
        double distance = calculateDistance(lat, lon, list->locations[i].latitude, list->locations[i].longitude);
        if (distance < min_distance) {
            min_distance = distance;
            closest_location = &list->locations[i];
        }
    }
    return closest_location;
}

void printLocation(Location *loc) {
    if (loc) {
        printf("Closest Location: %s\n", loc->name);
        printf("Coordinates: (%.6f, %.6f)\n", loc->latitude, loc->longitude);
    } else {
        printf("No locations available.\n");
    }
}

int main() {
    LocationList myLocations = {.count = 0};

    addLocation(&myLocations, "Home", 37.7749, -122.4194); // San Francisco
    addLocation(&myLocations, "Office", 37.7749, -122.4094); // Nearby Office
    addLocation(&myLocations, "Park", 37.7699, -122.4862); // Golden Gate Park
    addLocation(&myLocations, "Ocean", 37.8073, -122.3982); // Ocean Beach

    double user_latitude, user_longitude;
    printf("Enter your latitude: ");
    scanf("%lf", &user_latitude);
    printf("Enter your longitude: ");
    scanf("%lf", &user_longitude);

    Location *closest = findClosestLocation(&myLocations, user_latitude, user_longitude);
    
    printLocation(closest);
    
    printf("Would you like to find another location? (y/n): ");
    char response;
    while ((response = getchar()) != '\n' && response != EOF); // Clear input buffer
    response = getchar();

    while (response == 'y' || response == 'Y') {
        printf("Enter your latitude: ");
        scanf("%lf", &user_latitude);
        printf("Enter your longitude: ");
        scanf("%lf", &user_longitude);
        
        closest = findClosestLocation(&myLocations, user_latitude, user_longitude);
        printLocation(closest);
        
        printf("Would you like to find another location? (y/n): ");
        while ((response = getchar()) != '\n' && response != EOF); // Clear input buffer
        response = getchar();
    }

    printf("Thank you for using the GPS Navigation Simulation!\n");
    return 0;
}