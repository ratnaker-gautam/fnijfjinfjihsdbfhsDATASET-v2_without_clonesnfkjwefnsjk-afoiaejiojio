//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Constants
#define MAX_LOCATIONS 100
#define EARTH_RADIUS 6371.0  // in kilometers

typedef struct {
    char name[50];
    double latitude;
    double longitude;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int count;
} LocationList;

// Function to calculate distance between two coordinates
double calculateDistance(double lat1, double lon1, double lat2, double lon2) {
    double dlat = (lat2 - lat1) * M_PI / 180.0;
    double dlon = (lon2 - lon1) * M_PI / 180.0;
    lat1 = lat1 * M_PI / 180.0;
    lat2 = lat2 * M_PI / 180.0;

    double a = sin(dlat/2) * sin(dlat/2) +
               cos(lat1) * cos(lat2) *
               sin(dlon/2) * sin(dlon/2);
    double c = 2 * atan2(sqrt(a), sqrt(1-a));
    return EARTH_RADIUS * c; // Distance in kilometers
}

// Function to add a location to the list
void addLocation(LocationList *list, char *name, double latitude, double longitude) {
    if (list->count < MAX_LOCATIONS) {
        strncpy(list->locations[list->count].name, name, 50);
        list->locations[list->count].latitude = latitude;
        list->locations[list->count].longitude = longitude;
        list->count++;
    } else {
        printf("Location list is full!\n");
    }
}

// Function to find the nearest location
Location* findNearestLocation(LocationList *list, double latitude, double longitude) {
    double minDistance = -1;
    Location *nearestLocation = NULL;

    for (int i = 0; i < list->count; i++) {
        double distance = calculateDistance(latitude, longitude, 
                                            list->locations[i].latitude, 
                                            list->locations[i].longitude);

        if (minDistance == -1 || distance < minDistance) {
            minDistance = distance;
            nearestLocation = &list->locations[i];
        }
    }
    return nearestLocation;
}

// Function to display available locations
void displayLocations(LocationList *list) {
    printf("Available Locations:\n");
    for (int i = 0; i < list->count; i++) {
        printf("%d. %s (Lat: %.8f, Lon: %.8f)\n", 
               i + 1, list->locations[i].name, 
               list->locations[i].latitude, 
               list->locations[i].longitude);
    }
}

int main() {
    LocationList locationList;
    locationList.count = 0;

    // Adding locations
    addLocation(&locationList, "Statue of Liberty", 40.6892, -74.0445);
    addLocation(&locationList, "Eiffel Tower", 48.8584, 2.2945);
    addLocation(&locationList, "Great Wall of China", 40.4319, 116.5704);
    addLocation(&locationList, "Sydney Opera House", -33.8568, 151.2153);
    addLocation(&locationList, "Machu Picchu", -13.1631, -72.5449);

    double currentLatitude, currentLongitude;
    
    printf("Enter your current coordinates:\n");
    printf("Latitude: ");
    scanf("%lf", &currentLatitude);
    printf("Longitude: ");
    scanf("%lf", &currentLongitude);

    Location *nearest = findNearestLocation(&locationList, currentLatitude, currentLongitude);
    
    if (nearest != NULL) {
        printf("The nearest location is: %s at a distance of %.2f km\n", 
               nearest->name, calculateDistance(currentLatitude, currentLongitude, 
                                               nearest->latitude, nearest->longitude));
    } else {
        printf("No locations available!\n");
    }

    printf("\n");
    displayLocations(&locationList);

    return 0;
}