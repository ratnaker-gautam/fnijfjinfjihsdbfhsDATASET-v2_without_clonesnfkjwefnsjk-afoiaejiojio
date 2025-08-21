//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_LOCATIONS 10

typedef struct {
    char name[50];
    double latitude;
    double longitude;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int count;
} GPSNavigator;

void initializeNavigator(GPSNavigator *navigator) {
    navigator->count = 0;
}

void addLocation(GPSNavigator *navigator, const char *name, double latitude, double longitude) {
    if (navigator->count < MAX_LOCATIONS) {
        strncpy(navigator->locations[navigator->count].name, name, sizeof(navigator->locations[navigator->count].name) - 1);
        navigator->locations[navigator->count].latitude = latitude;
        navigator->locations[navigator->count].longitude = longitude;
        navigator->count++;
    } else {
        printf("Location list is full!\n");
    }
}

double calculateDistance(double lat1, double lon1, double lat2, double lon2) {
    // Haversine formula to calculate the distance between two geographical points
    const double R = 6371.0; // Earth's radius in kilometers
    double dLat = (lat2 - lat1) * M_PI / 180.0;
    double dLon = (lon2 - lon1) * M_PI / 180.0;

    double a = sin(dLat/2) * sin(dLat/2) +
               cos(lat1 * M_PI / 180.0) * cos(lat2 * M_PI / 180.0) *
               sin(dLon/2) * sin(dLon/2);
    double c = 2 * atan2(sqrt(a), sqrt(1-a));
    return R * c; // Distance in kilometers
}

void navigate(GPSNavigator *navigator, const char *destinationName) {
    Location *destination = NULL;
    
    for (int i = 0; i < navigator->count; i++) {
        if (strcmp(navigator->locations[i].name, destinationName) == 0) {
            destination = &navigator->locations[i];
            break;
        }
    }
    
    if (destination) {
        printf("Starting navigation to %s...\n", destination->name);
        // Assuming current location is (0.0, 0.0) for this example
        double currentLat = 0.0;
        double currentLon = 0.0;

        double distance = calculateDistance(currentLat, currentLon, destination->latitude, destination->longitude);
        printf("Distance to destination: %.2f km\n", distance);
        printf("You have arrived at %s. Enjoy your stay!\n", destination->name);
    } else {
        printf("Destination %s not found in the database.\n", destinationName);
    }
}

void displayLocations(GPSNavigator *navigator) {
    printf("Available Locations:\n");
    for (int i = 0; i < navigator->count; i++) {
        printf("%d: %s (Lat: %.2f, Lon: %.2f)\n", i + 1, navigator->locations[i].name, navigator->locations[i].latitude, navigator->locations[i].longitude);
    }
}

int main() {
    GPSNavigator navigator;
    initializeNavigator(&navigator);

    addLocation(&navigator, "Central Park", 40.785091, -73.968285);
    addLocation(&navigator, "Statue of Liberty", 40.689247, -74.044502);
    addLocation(&navigator, "Times Square", 40.7580, -73.9855);
    
    displayLocations(&navigator);
    
    char destination[50];
    printf("Enter the name of the location you want to navigate to: ");
    fgets(destination, sizeof(destination), stdin);
    
    // Remove newline character from the input
    destination[strcspn(destination, "\n")] = 0;

    navigate(&navigator, destination);

    return 0;
}