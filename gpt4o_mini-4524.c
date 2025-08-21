//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOCATIONS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    double latitude;
    double longitude;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int count;
} GPS;

void initializeGPS(GPS *gps) {
    gps->count = 0;
}

void addLocation(GPS *gps, const char *name, double latitude, double longitude) {
    if (gps->count < MAX_LOCATIONS) {
        strcpy(gps->locations[gps->count].name, name);
        gps->locations[gps->count].latitude = latitude;
        gps->locations[gps->count].longitude = longitude;
        gps->count++;
    } else {
        printf("Location database is full!\n");
    }
}

void displayLocations(const GPS *gps) {
    printf("\nAvailable Locations:\n");
    for (int i = 0; i < gps->count; i++) {
        printf("%d. %s (Lat: %.6f, Long: %.6f)\n", 
                i + 1, gps->locations[i].name, 
                gps->locations[i].latitude, 
                gps->locations[i].longitude);
    }
}

void findNearestLocation(const GPS *gps, double userLat, double userLong) {
    double nearestDistance = 1e10;
    int nearestIndex = -1;

    for (int i = 0; i < gps->count; i++) {
        double distance = ((gps->locations[i].latitude - userLat) * (gps->locations[i].latitude - userLat)) +
                          ((gps->locations[i].longitude - userLong) * (gps->locations[i].longitude - userLong));

        if (distance < nearestDistance) {
            nearestDistance = distance;
            nearestIndex = i;
        }
    }

    if (nearestIndex != -1) {
        printf("\nNearest Location:\n");
        printf("Name: %s (Lat: %.6f, Long: %.6f)\n", 
                gps->locations[nearestIndex].name, 
                gps->locations[nearestIndex].latitude, 
                gps->locations[nearestIndex].longitude);
    } else {
        printf("No locations available.\n");
    }
}

void simulateNavigation(GPS *gps) {
    double userLatitude;
    double userLongitude;

    printf("\nEnter your current location (Latitude Longitude): ");
    scanf("%lf %lf", &userLatitude, &userLongitude);
    
    findNearestLocation(gps, userLatitude, userLongitude);
}

int main() {
    GPS gps;
    initializeGPS(&gps);

    addLocation(&gps, "Home", 37.7749, -122.4194);
    addLocation(&gps, "Office", 37.7849, -122.4094);
    addLocation(&gps, "Park", 37.7599, -122.4148);
    addLocation(&gps, "Mall", 37.7840, -122.4005);

    while (1) {
        int choice;
        printf("\nGPS Navigation System\n");
        printf("1. Display Locations\n");
        printf("2. Simulate Navigation\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayLocations(&gps);
                break;
            case 2:
                simulateNavigation(&gps);
                break;
            case 3:
                printf("Exiting the program.\n");
                return 0;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}