//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Constants representing the Earth radius in kilometers
#define EARTH_RADIUS 6371.0

// Structure for a location on the map
typedef struct {
    char name[50];
    double latitude;
    double longitude;
} Location;

// Function to calculate the distance between two points using the Haversine formula
double haversine(double lat1, double lon1, double lat2, double lon2) {
    double dlat = (lat2 - lat1) * M_PI / 180.0;
    double dlon = (lon2 - lon1) * M_PI / 180.0;

    lat1 = lat1 * M_PI / 180.0;
    lat2 = lat2 * M_PI / 180.0;

    double a = sin(dlat / 2) * sin(dlat / 2) + cos(lat1) * cos(lat2) * sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    
    return EARTH_RADIUS * c; // Distance in kilometers
}

// Function to display available locations
void displayLocations(Location locations[], int size) {
    printf("Available Locations:\n");
    for (int i = 0; i < size; i++) {
        printf("%d. %s (Lat: %.6f, Lon: %.6f)\n", i + 1, locations[i].name, locations[i].latitude, locations[i].longitude);
    }
}

// Function to get the user's choice of destination
int getUserDestination(int max) {
    int choice;
    printf("Select your destination by number (1 to %d): ", max);
    scanf("%d", &choice);
    return choice - 1; // User input is zero-indexed
}

// Main function
int main() {
    Location locations[] = {
        {"Point A", 34.052235, -118.243683},
        {"Point B", 36.169941, -115.139832},
        {"Point C", 40.712776, -74.005974},
        {"Point D", 51.507351, -0.127758}
    };
    int numLocations = sizeof(locations) / sizeof(locations[0]);

    displayLocations(locations, numLocations);

    int destIndex = getUserDestination(numLocations);
    if (destIndex < 0 || destIndex >= numLocations) {
        printf("Invalid selection. Exiting program.\n");
        return 1;
    }

    double userLat, userLon;
    printf("Enter your current location (latitude and longitude): ");
    scanf("%lf %lf", &userLat, &userLon);

    double distance = haversine(userLat, userLon, locations[destIndex].latitude, locations[destIndex].longitude);
    
    printf("You are currently %.2f km away from %s.\n", distance, locations[destIndex].name);
    
    // Providing simple navigation instruction
    if (distance < 1.0) {
        printf("You have arrived at your destination %s!\n", locations[destIndex].name);
    } else {
        printf("Navigate towards %s.\n", locations[destIndex].name);
    }

    return 0;
}