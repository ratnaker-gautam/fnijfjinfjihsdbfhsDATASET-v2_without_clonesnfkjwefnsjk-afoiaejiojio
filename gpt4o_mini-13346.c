//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: sophisticated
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

void initializeLocationList(LocationList* list) {
    list->count = 0;
}

void addLocation(LocationList* list, const char* name, double latitude, double longitude) {
    if (list->count < MAX_LOCATIONS) {
        strcpy(list->locations[list->count].name, name);
        list->locations[list->count].latitude = latitude;
        list->locations[list->count].longitude = longitude;
        list->count++;
    } else {
        printf("Location list is full!\n");
    }
}

double toRadians(double degrees) {
    return degrees * (M_PI / 180.0);
}

double haversine(double lat1, double lon1, double lat2, double lon2) {
    lat1 = toRadians(lat1);
    lon1 = toRadians(lon1);
    lat2 = toRadians(lat2);
    lon2 = toRadians(lon2);

    double dlat = lat2 - lat1;
    double dlon = lon2 - lon1;

    double a = sin(dlat / 2) * sin(dlat / 2) +
               cos(lat1) * cos(lat2) *
               sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    return EARTH_RADIUS * c; // Distance in kilometers
}

void findNearestLocation(LocationList* list, double userLat, double userLon) {
    if (list->count == 0) {
        printf("No locations available.\n");
        return;
    }

    double nearestDistance = haversine(userLat, userLon, list->locations[0].latitude, list->locations[0].longitude);
    Location nearestLocation = list->locations[0];

    for (int i = 1; i < list->count; i++) {
        double distance = haversine(userLat, userLon, list->locations[i].latitude, list->locations[i].longitude);
        if (distance < nearestDistance) {
            nearestDistance = distance;
            nearestLocation = list->locations[i];
        }
    }

    printf("Nearest location: %s (%.6f, %.6f) - Distance: %.2f km\n", 
            nearestLocation.name, nearestLocation.latitude, nearestLocation.longitude, nearestDistance);
}

void showLocationList(LocationList* list) {
    printf("Available locations:\n");
    for (int i = 0; i < list->count; i++) {
        printf("%d. %s (%.6f, %.6f)\n", i + 1, list->locations[i].name, list->locations[i].latitude, list->locations[i].longitude);
    }
}

int main() {
    LocationList myLocations;
    initializeLocationList(&myLocations);

    addLocation(&myLocations, "Statue of Liberty", 40.6892, -74.0445);
    addLocation(&myLocations, "Eiffel Tower", 48.8584, 2.2945);
    addLocation(&myLocations, "Taj Mahal", 27.1751, 78.0421);
    addLocation(&myLocations, "Great Wall of China", 40.4319, 116.5704);
    
    double userLatitude, userLongitude;
    
    printf("Enter your current latitude: ");
    scanf("%lf", &userLatitude);
    printf("Enter your current longitude: ");
    scanf("%lf", &userLongitude);
    
    findNearestLocation(&myLocations, userLatitude, userLongitude);
    showLocationList(&myLocations);

    return 0;
}