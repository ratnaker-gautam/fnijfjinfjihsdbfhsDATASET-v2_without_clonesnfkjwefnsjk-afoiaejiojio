//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to hold geographical coordinates
typedef struct {
    double latitude;
    double longitude;
} Coordinates;

// Structure to represent a location with a name and coordinates
typedef struct {
    char name[50];
    Coordinates coords;
} Location;

// Function to calculate the distance between two coordinates using Haversine formula
double haversine(Coordinates coord1, Coordinates coord2) {
    const double R = 6371.0; // Radius of the Earth in kilometers
    double lat1 = coord1.latitude * (3.141592653589793 / 180.0);
    double lon1 = coord1.longitude * (3.141592653589793 / 180.0);
    double lat2 = coord2.latitude * (3.141592653589793 / 180.0);
    double lon2 = coord2.longitude * (3.141592653589793 / 180.0);
    
    double dlat = lat2 - lat1;
    double dlon = lon2 - lon1;
    
    double a = (sin(dlat / 2) * sin(dlat / 2)) +
               (cos(lat1) * cos(lat2) * sin(dlon / 2) * sin(dlon / 2));
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    
    return R * c; // Distance in kilometers
}

// Function to create a location
Location createLocation(const char *name, double latitude, double longitude) {
    Location loc;
    strncpy(loc.name, name, 49);
    loc.name[49] = '\0';  // Ensure null-termination
    loc.coords.latitude = latitude;
    loc.coords.longitude = longitude;
    return loc;
}

// Function to print location details
void printLocation(Location loc) {
    printf("Location: %s\n", loc.name);
    printf("Coordinates: %.6f, %.6f\n", loc.coords.latitude, loc.coords.longitude);
}

// Function to initiate GPS navigation simulation
void gpsNavigationSimulation() {
    // Define various locations of interest
    Location locs[5];
    locs[0] = createLocation("Home", 40.7128, -74.0060);
    locs[1] = createLocation("Work", 40.7580, -73.9855);
    locs[2] = createLocation("Cafeteria", 40.7306, -73.9352);
    locs[3] = createLocation("Park", 40.7851, -73.9683);
    locs[4] = createLocation("Supermarket", 40.6782, -73.9441);

    // Print all locations
    printf("Available Locations:\n");
    for(int i = 0; i < 5; i++) {
        printLocation(locs[i]);
    }

    // Take user input for starting point and destination
    char startName[50], destName[50];
    printf("\nEnter the starting location name: ");
    fgets(startName, 50, stdin);
    startName[strcspn(startName, "\n")] = 0; // Remove trailing newline

    printf("Enter the destination location name: ");
    fgets(destName, 50, stdin);
    destName[strcspn(destName, "\n")] = 0; // Remove trailing newline

    // Locate the start and destination
    Location startLoc, destLoc;
    int foundStart = 0, foundDest = 0;

    for (int i = 0; i < 5; i++) {
        if (strcmp(locs[i].name, startName) == 0) {
            startLoc = locs[i];
            foundStart = 1;
        }
        if (strcmp(locs[i].name, destName) == 0) {
            destLoc = locs[i];
            foundDest = 1;
        }
    }

    if (!foundStart || !foundDest) {
        printf("One or both locations not found. Please check the names.\n");
        return;
    }

    // Calculate distance
    double distance = haversine(startLoc.coords, destLoc.coords);
    printf("\nStarting from %s to %s:\n", startLoc.name, destLoc.name);
    printf("Distance: %.2f km\n", distance);

    // Simulate navigation
    printf("Navigating...\n");
    for (int i = 0; i < 3; i++) {
        printf("Moving towards %s...\n", destLoc.name);
        sleep(1); // Simulate time taken to reach
    }
    printf("You have arrived at %s!\n", destLoc.name);
}

int main() {
    gpsNavigationSimulation();
    return 0;
}