//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <time.h>

// Struct for Locations
typedef struct {
    char name[50];
    double latitude;
    double longitude;
} Location;

// Struct for Navigation Command
typedef struct {
    Location destination;
    double distance;
    char path[200];
} Navigation;

// Function to calculate the distance between two geographical points
double calculateDistance(double lat1, double lon1, double lat2, double lon2) {
    const double R = 6371; // Radius of the Earth in kilometers
    double dLat = (lat2 - lat1) * M_PI / 180;
    double dLon = (lon2 - lon1) * M_PI / 180;

    double a = sin(dLat / 2) * sin(dLat / 2) + 
               cos(lat1 * M_PI / 180) * cos(lat2 * M_PI / 180) * 
               sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    return R * c; // Distance in kilometers
}

// Function to simulate navigation process
void navigate(Navigation *nav) {
    printf("Navigating to %s...\n", nav->destination.name);
    printf("Estimated Distance: %.2f km\n", nav->distance);

    // Simulate navigation steps
    char steps[5][50] = {
        "Turn left at the river.",
        "Continue straight for 2 kilometers.",
        "Take a right at the old oak tree.",
        "Merge onto Highway 77.",
        "Arrived at your destination!"
    };

    for (int i = 0; i < 5; i++) {
        printf("Step %d: %s\n", i + 1, steps[i]);
        usleep(1000000); // Simulate time delay for each step
    }
}

// Function to initialize a location
void initializeLocation(Location *loc, char *name, double latitude, double longitude) {
    strcpy(loc->name, name);
    loc->latitude = latitude;
    loc->longitude = longitude;
}

// Function to display the menu
void displayMenu() {
    printf("Welcome to Mind-Bending GPS Navigation!\n");
    printf("1. Initialize Locations\n");
    printf("2. Calculate Distance\n");
    printf("3. Start Navigation\n");
    printf("4. Exit\n");
    printf("Choose an option: ");
}

// Main function
int main() {
    Location loc1, loc2;
    Navigation nav;
    int choice;

    initializeLocation(&loc1, "Location A", 36.12, -86.67); // Nashville, TN
    initializeLocation(&loc2, "Location B", 34.05, -118.25); // Los Angeles, CA

    while (1) {
        displayMenu();
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("Initialized Locations: \n");
                printf("1. %s (%.2f, %.2f)\n", loc1.name, loc1.latitude, loc1.longitude);
                printf("2. %s (%.2f, %.2f)\n", loc2.name, loc2.latitude, loc2.longitude);
                break;
            case 2:
                nav.distance = calculateDistance(loc1.latitude, loc1.longitude, loc2.latitude, loc2.longitude);
                printf("Distance between %s and %s: %.2f km\n", loc1.name, loc2.name, nav.distance);
                break;
            case 3:
                nav.destination = loc2;
                nav.distance = calculateDistance(loc1.latitude, loc1.longitude, loc2.latitude, loc2.longitude);
                navigate(&nav);
                break;
            case 4:
                printf("Exiting the navigation system. Safe travels!\n");
                exit(0);
            default:
                printf("Invalid option, please try again.\n");
                break;
        }
    }

    return 0;
}