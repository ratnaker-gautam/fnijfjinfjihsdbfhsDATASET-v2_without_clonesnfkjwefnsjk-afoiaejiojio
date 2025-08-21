//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LOCATIONS 100
#define DELTA 0.0001

typedef struct {
    double latitude;
    double longitude;
    char name[30];
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int size;
} LocationList;

void addLocation(LocationList *list, double lat, double lon, const char *name) {
    if (list->size < MAX_LOCATIONS) {
        list->locations[list->size].latitude = lat;
        list->locations[list->size].longitude = lon;
        strncpy(list->locations[list->size].name, name, 29);
        list->locations[list->size].name[29] = '\0'; // Ensure null termination
        list->size++;
        printf("Location '%s' added!\n", name);
    } else {
        printf("Location list is full!\n");
    }
}

double calculateDistance(double lat1, double lon1, double lat2, double lon2) {
    const double R = 6371.0; // Radius of the earth in km
    double dLat = (lat2 - lat1) * (M_PI / 180.0);
    double dLon = (lon2 - lon1) * (M_PI / 180.0);
    double a = sin(dLat / 2) * sin(dLat / 2) +
               cos(lat1 * (M_PI / 180.0)) * cos(lat2 * (M_PI / 180.0)) * 
               sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return R * c; // Distance in km
}

void findNearestLocation(LocationList *list, double latitude, double longitude) {
    double minDistance = __DBL_MAX__;
    Location nearestLocation = {0};

    for (int i = 0; i < list->size; i++) {
        double distance = calculateDistance(latitude, longitude, 
                                             list->locations[i].latitude, 
                                             list->locations[i].longitude);
        if (distance < minDistance) {
            minDistance = distance;
            nearestLocation = list->locations[i];
        }
    }

    if (minDistance < __DBL_MAX__) {
        printf("The nearest location is '%s' at a distance of %.2f km.\n", 
               nearestLocation.name, minDistance);
    } else {
        printf("No locations available to determine the nearest one.\n");
    }
}

void displayLocations(LocationList *list) {
    printf("\nAvailable Locations:\n");
    for (int i = 0; i < list->size; i++) {
        printf("%d: %s (%.6f, %.6f)\n", i + 1, list->locations[i].name,
               list->locations[i].latitude, list->locations[i].longitude);
    }
}

int main() {
    LocationList locationList = {0};
    addLocation(&locationList, 40.748817, -73.985428, "Empire State Building");
    addLocation(&locationList, 41.902782, 12.496366, "Colosseum");
    addLocation(&locationList, 51.507351, -0.127758, "Big Ben");
    
    double userLat, userLon;
    
    printf("Enter your current location (latitude and longitude): ");
    if (scanf("%lf %lf", &userLat, &userLon) != 2) {
        fprintf(stderr, "Invalid input. Please enter numerical latitude and longitude.\n");
        return 1;
    }

    displayLocations(&locationList);
    findNearestLocation(&locationList, userLat, userLon);
    
    return 0;
}