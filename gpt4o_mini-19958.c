//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <unistd.h>

#define MAX_LOCATIONS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    double latitude;
    double longitude;
} Location;

Location locationDB[MAX_LOCATIONS];
int locationCount = 0;

void addLocation(const char* name, double latitude, double longitude) {
    if (locationCount >= MAX_LOCATIONS) {
        printf("Location database is full!\n");
        return;
    }
    strncpy(locationDB[locationCount].name, name, MAX_NAME_LENGTH);
    locationDB[locationCount].latitude = latitude;
    locationDB[locationCount].longitude = longitude;
    locationCount++;
}

double calculateDistance(double lat1, double lon1, double lat2, double lon2) {
    // Haversine formula to calculate distance between two points on the Earth
    const double R = 6371.0; // Radius of the earth in km
    double dLat = (lat2 - lat1) * M_PI / 180.0;
    double dLon = (lon2 - lon1) * M_PI / 180.0;

    double a = sin(dLat / 2) * sin(dLat / 2) +
               cos(lat1 * M_PI / 180.0) * cos(lat2 * M_PI / 180.0) *
               sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return R * c; // Distance in km
}

void displayLocations() {
    printf("Available Locations:\n");
    for (int i = 0; i < locationCount; i++) {
        printf("%d: %s (Lat: %.6f, Lon: %.6f)\n",
               i + 1, locationDB[i].name, locationDB[i].latitude, locationDB[i].longitude);
    }
}

void navigateToLocation(int index) {
    if (index < 0 || index >= locationCount) {
        printf("Invalid location selection!\n");
        return;
    }
    printf("Starting navigation to %s...\n", locationDB[index].name);
    for (int i = 0; i <= 100; i += 20) {
        printf("Recalculating your position... %d%% completed.\n", i);
        sleep(1); // Simulating delay
    }
    printf("You have arrived at %s!\n", locationDB[index].name);
}

void interactiveMenu() {
    int choice, idx;
    do {
        printf("\n--- GPS Navigation System ---\n");
        printf("1. Add location\n");
        printf("2. Display locations\n");
        printf("3. Navigate to a location\n");
        printf("4. Exit\n");
        printf("Select an option (1-4): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                char name[MAX_NAME_LENGTH];
                double lat, lon;
                printf("Enter location name: ");
                scanf("%s", name);
                printf("Enter latitude: ");
                scanf("%lf", &lat);
                printf("Enter longitude: ");
                scanf("%lf", &lon);
                addLocation(name, lat, lon);
                break;
            }
            case 2:
                displayLocations();
                break;
            case 3:
                displayLocations();
                printf("Enter the number of the location to navigate to: ");
                scanf("%d", &idx);
                navigateToLocation(idx - 1);
                break;
            case 4:
                printf("Exiting... Safe travels!\n");
                break;
            default:
                printf("Invalid option! Please try again.\n");
        }
    } while (choice != 4);
}

int main() {
    // Preload some fictional locations
    addLocation("Emerald Lake", 48.1234, -116.6789);
    addLocation("Mystic Falls", 45.6789, -123.4567);
    addLocation("Whispering Pines", 34.5678, -98.7654);

    interactiveMenu();
    return 0;
}