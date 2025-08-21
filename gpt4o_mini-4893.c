//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <string.h>

// Define a structure to represent a location
typedef struct {
    char name[50];
    double latitude;
    double longitude;
} Location;

// Function to print distance to the destination
void printDistance(Location current, Location destination) {
    printf("Distance to %s: Calculating...\n", destination.name);
}

// Function to provide navigation instructions
void provideInstructions(Location current, Location destination) {
    printf("Navigating from %s to %s...\n", current.name, destination.name);
    printf("Head north for 2 km.\n");
    printf("Turn right at the intersection.\n");
    printf("Continue straight for 1 km.\n");
    printf("Arrival at %s.\n", destination.name);
}

// Function to simulate GPS Navigation
void gpsNavigation(Location currentLocation, Location destination) {
    printDistance(currentLocation, destination);
    provideInstructions(currentLocation, destination);
}

int main() {
    // Define locations
    Location currentLocation;
    strcpy(currentLocation.name, "Central Park");
    currentLocation.latitude = 40.785091;
    currentLocation.longitude = -73.968285;

    Location destination;
    strcpy(destination.name, "Times Square");
    destination.latitude = 40.7580;
    destination.longitude = -73.9855;

    // Simulate navigation
    printf("GPS Navigation Simulation\n");
    printf("==========================\n");
    
    gpsNavigation(currentLocation, destination);
    
    printf("\nNavigation complete!\n");

    return 0;
}