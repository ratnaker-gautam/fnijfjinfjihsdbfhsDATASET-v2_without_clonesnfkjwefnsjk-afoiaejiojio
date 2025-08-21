//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LOCATIONS 100
#define EARTH_RADIUS 6371.0 // Earth radius in kilometers

typedef struct {
    char name[100];
    double latitude;
    double longitude;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int count;
} LocationList;

double toRadians(double degree) {
    return degree * M_PI / 180.0;
}

double haversine(double lat1, double lon1, double lat2, double lon2) {
    double dLat = toRadians(lat2 - lat1);
    double dLon = toRadians(lon2 - lon1);
    
    lat1 = toRadians(lat1);
    lat2 = toRadians(lat2);

    double a = sin(dLat / 2) * sin(dLat / 2) +
               cos(lat1) * cos(lat2) *
               sin(dLon / 2) * sin(dLon / 2); 
    double c = 2 * atan2(sqrt(a), sqrt(1 - a)); 
    return EARTH_RADIUS * c; // Distance in kilometers
}

void addLocation(LocationList *list, const char *name, double latitude, double longitude) {
    if (list->count < MAX_LOCATIONS) {
        strncpy(list->locations[list->count].name, name, sizeof(list->locations[list->count].name) - 1);
        list->locations[list->count].name[sizeof(list->locations[list->count].name) - 1] = '\0';
        list->locations[list->count].latitude = latitude;
        list->locations[list->count].longitude = longitude;
        list->count++;
    } else {
        printf("Location list is full!\n");
    }
}

void displayLocations(const LocationList *list) {
    printf("Available Locations:\n");
    for (int i = 0; i < list->count; i++) {
        printf("%d: %s (Lat: %.6f, Lon: %.6f)\n", i+1, list->locations[i].name, list->locations[i].latitude, list->locations[i].longitude);
    }
}

void navigateTo(LocationList *list) {
    double userLatitude, userLongitude;
    printf("Enter your current latitude: ");
    scanf("%lf", &userLatitude);
    printf("Enter your current longitude: ");
    scanf("%lf", &userLongitude);
    
    if (list->count == 0) {
        printf("No locations available for navigation.\n");
        return;
    }

    int closestIndex = -1;
    double closestDistance = -1;
    
    for (int i = 0; i < list->count; i++) {
        double distance = haversine(userLatitude, userLongitude, list->locations[i].latitude, list->locations[i].longitude);
        
        if (closestDistance < 0 || distance < closestDistance) {
            closestDistance = distance;
            closestIndex = i;
        }
    }

    if (closestIndex != -1) {
        printf("Closest location: %s, Distance: %.2f km\n", list->locations[closestIndex].name, closestDistance);
    }
}

int main() {
    LocationList myLocations = {0};

    addLocation(&myLocations, "Central Park", 40.785091, -73.968285);
    addLocation(&myLocations, "Statue of Liberty", 40.689247, -74.044502);
    addLocation(&myLocations, "Eiffel Tower", 48.858844, 2.294351);
    addLocation(&myLocations, "Great Wall of China", 40.431908, 116.570374);
    
    while (1) {
        printf("\nGPS Navigation Simulation Menu:\n");
        printf("1. Display Locations\n");
        printf("2. Navigate to Closest Location\n");
        printf("3. Exit\n");
        printf("Choose an option: ");
        int choice;
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                displayLocations(&myLocations);
                break;
            case 2:
                navigateTo(&myLocations);
                break;
            case 3:
                printf("Exiting the program.\n");
                exit(0);
            default:
                printf("Invalid option! Please choose again.\n");
                break;
        }
    }

    return 0;
}