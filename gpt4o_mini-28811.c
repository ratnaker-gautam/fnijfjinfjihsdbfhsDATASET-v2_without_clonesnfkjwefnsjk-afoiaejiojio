//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_LOCATIONS 100

typedef struct {
    char name[50];
    double latitude;
    double longitude;
} Location;

Location locations[MAX_LOCATIONS];
int locationCount = 0;

void addLocation(const char *name, double latitude, double longitude) {
    if (locationCount < MAX_LOCATIONS) {
        strncpy(locations[locationCount].name, name, sizeof(locations[locationCount].name) - 1);
        locations[locationCount].latitude = latitude;
        locations[locationCount].longitude = longitude;
        locationCount++;
    } else {
        printf("Location limit reached.\n");
    }
}

double calculateDistance(double lat1, double lon1, double lat2, double lon2) {
    return sqrt(pow(lat2 - lat1, 2) + pow(lon2 - lon1, 2));
}

void displayLocations() {
    printf("\nAvailable Locations:\n");
    for (int i = 0; i < locationCount; i++) {
        printf("%d: %s (%.2f, %.2f)\n", i + 1, locations[i].name, locations[i].latitude, locations[i].longitude);
    }
}

void navigate(Location start, Location destination) {
    double distance = calculateDistance(start.latitude, start.longitude, destination.latitude, destination.longitude);
    printf("Navigating from %s to %s...\n", start.name, destination.name);
    printf("Estimated distance: %.2f units.\n", distance);
}

int main() {
    int choice;
    char name[50];
    double lat, lon;

    // Sample locations
    addLocation("Home", 12.3456, 65.4321);
    addLocation("Work", 11.2345, 64.3210);
    addLocation("Park", 10.1234, 63.2109);
    addLocation("Mall", 13.4567, 66.5432);

    while (1) {
        displayLocations();
        
        printf("Please enter the number of the starting location (0 to quit): ");
        scanf("%d", &choice);
        
        if (choice == 0) {
            printf("Exiting the GPS Navigation Simulation. Have a good day!\n");
            break;
        }

        if (choice < 1 || choice > locationCount) {
            printf("Invalid choice, please try again.\n");
            continue;
        }

        Location start = locations[choice - 1];

        printf("Please enter the number of the destination location: ");
        scanf("%d", &choice);
        
        if (choice < 1 || choice > locationCount) {
            printf("Invalid choice, please try again.\n");
            continue;
        }

        Location destination = locations[choice - 1];

        // Navigate to the desired location
        navigate(start, destination);
    }

    return 0;
}