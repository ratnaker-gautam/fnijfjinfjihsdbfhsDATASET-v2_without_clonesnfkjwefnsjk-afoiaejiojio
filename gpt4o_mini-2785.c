//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOCATIONS 100
#define MAX_NAME_LENGTH 50
#define EARTH_RADIUS 6371.0 // Earth's radius in kilometers

typedef struct {
    char name[MAX_NAME_LENGTH];
    double latitude;
    double longitude;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int count;
} LocationList;

LocationList locList;

void initializeLocations() {
    locList.count = 0;
    // Initialize some locations
    strcpy(locList.locations[locList.count].name, "New York");
    locList.locations[locList.count].latitude = 40.712776;
    locList.locations[locList.count].longitude = -74.005974;
    locList.count++;

    strcpy(locList.locations[locList.count].name, "Los Angeles");
    locList.locations[locList.count].latitude = 34.052235;
    locList.locations[locList.count].longitude = -118.243683;
    locList.count++;

    strcpy(locList.locations[locList.count].name, "Chicago");
    locList.locations[locList.count].latitude = 41.878113;
    locList.locations[locList.count].longitude = -87.629799;
    locList.count++;
}

double toRadians(double degree) {
    return degree * (3.14159265358979323846 / 180.0);
}

double haversine(double lat1, double lon1, double lat2, double lon2) {
    double dlat = toRadians(lat2 - lat1);
    double dlon = toRadians(lon2 - lon1);
    double a = sin(dlat / 2) * sin(dlat / 2) +
               cos(toRadians(lat1)) * cos(toRadians(lat2)) *
               sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return EARTH_RADIUS * c;
}

void displayLocations() {
    printf("Available Locations:\n");
    for (int i = 0; i < locList.count; i++) {
        printf("%d: %s (%.6f, %.6f)\n", i + 1,
               locList.locations[i].name,
               locList.locations[i].latitude,
               locList.locations[i].longitude);
    }
}

void navigationSimulation() {
    int startIndex, endIndex;
    double distance;
    char startName[MAX_NAME_LENGTH];
    char endName[MAX_NAME_LENGTH];

    printf("Enter the name of the start location: ");
    fgets(startName, MAX_NAME_LENGTH, stdin);
    startName[strcspn(startName, "\n")] = 0; // Remove newline character

    printf("Enter the name of the end location: ");
    fgets(endName, MAX_NAME_LENGTH, stdin);
    endName[strcspn(endName, "\n")] = 0; // Remove newline character

    startIndex = -1;
    endIndex = -1;

    for (int i = 0; i < locList.count; i++) {
        if (strcmp(locList.locations[i].name, startName) == 0) {
            startIndex = i;
        }
        if (strcmp(locList.locations[i].name, endName) == 0) {
            endIndex = i;
        }
    }

    if (startIndex != -1 && endIndex != -1) {
        distance = haversine(locList.locations[startIndex].latitude,
                             locList.locations[startIndex].longitude,
                             locList.locations[endIndex].latitude,
                             locList.locations[endIndex].longitude);
        printf("Distance from %s to %s is: %.2f km\n",
               locList.locations[startIndex].name,
               locList.locations[endIndex].name,
               distance);
    } else {
        printf("One or both locations not found.\n");
    }
}

int main() {
    initializeLocations();
    
    char choice;
    do {
        printf("\nGPS Navigation Simulation:\n");
        displayLocations();
        navigationSimulation();

        printf("\nWould you like to calculate another distance? (y/n): ");
        scanf(" %c", &choice);
        getchar(); // consume the newline character
    } while (choice == 'y' || choice == 'Y');

    return 0;
}