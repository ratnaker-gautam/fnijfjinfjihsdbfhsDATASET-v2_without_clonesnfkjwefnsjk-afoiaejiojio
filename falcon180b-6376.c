//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Define the earth's radius in miles
#define EARTH_RADIUS 3958.75

// Define the maximum number of locations that can be stored
#define MAX_LOCATIONS 100

// Define the structure for a location
typedef struct {
    double latitude;
    double longitude;
    char name[50];
} Location;

// Define the structure for the GPS device
typedef struct {
    double latitude;
    double longitude;
    char name[50];
    int numLocations;
    Location locations[MAX_LOCATIONS];
} GPS;

// Function to calculate the distance between two points on the earth's surface
double calculateDistance(double lat1, double lon1, double lat2, double lon2) {
    double dLat = lat2 - lat1;
    double dLon = lon2 - lon1;
    double a = sin(dLat / 2) * sin(dLat / 2) + cos(lat1) * cos(lat2) * sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return EARTH_RADIUS * c;
}

// Function to add a location to the GPS device
void addLocation(GPS *gps) {
    printf("Enter the name of the location: ");
    scanf("%s", gps->name);
    printf("Enter the latitude of the location: ");
    scanf("%lf", &gps->latitude);
    printf("Enter the longitude of the location: ");
    scanf("%lf", &gps->longitude);
    gps->numLocations++;
}

// Function to display the current location and nearby locations
void displayLocations(GPS *gps) {
    printf("Current location: %s\n", gps->name);
    for (int i = 0; i < gps->numLocations; i++) {
        double distance = calculateDistance(gps->latitude, gps->longitude, gps->locations[i].latitude, gps->locations[i].longitude);
        if (distance <= 10) {
            printf("Nearby location: %s (%.2lf miles away)\n", gps->locations[i].name, distance);
        }
    }
}

// Function to simulate GPS navigation
void gpsNavigation(GPS *gps) {
    srand(time(NULL));
    int choice;
    do {
        printf("\nGPS Navigation Menu:\n");
        printf("1. Add location\n");
        printf("2. Display current location and nearby locations\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                addLocation(gps);
                break;
            case 2:
                displayLocations(gps);
                break;
            case 3:
                printf("Exiting GPS Navigation...\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice!= 3);
}

int main() {
    GPS gps;
    strcpy(gps.name, "Current Location");
    gps.latitude = 37.7749;
    gps.longitude = -122.4194;
    gps.numLocations = 0;

    gpsNavigation(&gps);

    return 0;
}