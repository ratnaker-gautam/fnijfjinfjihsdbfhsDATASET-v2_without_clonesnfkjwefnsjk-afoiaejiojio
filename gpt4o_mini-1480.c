//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: immersive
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

Location locations[MAX_LOCATIONS];
int location_count = 0;

double toRadians(double degree) {
    return degree * (M_PI / 180.0);
}

double calculateDistance(double lat1, double lon1, double lat2, double lon2) {
    const double R = 6371.0; // Radius of the Earth in km
    double dLat = toRadians(lat2 - lat1);
    double dLon = toRadians(lon2 - lon1);
    
    double a = sin(dLat/2) * sin(dLat/2) +
               cos(toRadians(lat1)) * cos(toRadians(lat2)) *
               sin(dLon/2) * sin(dLon/2);
    
    double c = 2 * atan2(sqrt(a), sqrt(1-a));
    return R * c; // Distance in km
}

void addLocation(char *name, double latitude, double longitude) {
    if (location_count < MAX_LOCATIONS) {
        strncpy(locations[location_count].name, name, MAX_NAME_LENGTH);
        locations[location_count].latitude = latitude;
        locations[location_count].longitude = longitude;
        location_count++;
    } else {
        printf("Maximum location limit reached!\n");
    }
}

void displayLocations() {
    printf("Available Locations:\n");
    for (int i = 0; i < location_count; i++) {
        printf("%d. %s - Latitude: %.6f, Longitude: %.6f\n", 
               i + 1, locations[i].name, locations[i].latitude, locations[i].longitude);
    }
}

void findNearestLocation(double user_latitude, double user_longitude) {
    double min_distance = -1;
    int nearest_index = -1;

    for (int i = 0; i < location_count; i++) {
        double distance = calculateDistance(user_latitude, user_longitude, 
                                            locations[i].latitude, locations[i].longitude);
        
        if (min_distance < 0 || distance < min_distance) {
            min_distance = distance;
            nearest_index = i;
        }
    }

    if (nearest_index >= 0) {
        printf("Nearest Location: %s (%.2f km away)\n", locations[nearest_index].name, min_distance);
    } else {
        printf("No locations available to navigate to.\n");
    }
}

int main() {
    char command[10];
    char name[MAX_NAME_LENGTH];
    double latitude, longitude, user_latitude, user_longitude;

    // Adding pre-defined locations
    addLocation("Central Park", 40.785091, -73.968285);
    addLocation("Statue of Liberty", 40.689247, -74.044502);
    addLocation("Times Square", 40.7580, -73.9855);
    
    printf("Welcome to the GPS Navigation Simulation!\n");

    while (1) {
        printf("\nCommands:\n");
        printf("1. Show Locations\n");
        printf("2. Set User Location\n");
        printf("3. Find Nearest Location\n");
        printf("4. Exit\n");
        printf("Enter command: ");
        fgets(command, sizeof(command), stdin);
        
        switch (atoi(command)) {
            case 1:
                displayLocations();
                break;
            case 2:
                printf("Enter Latitude: ");
                scanf("%lf", &user_latitude);
                printf("Enter Longitude: ");
                scanf("%lf", &user_longitude);
                while (getchar() != '\n'); // Clear input buffer
                printf("User Location Set to (%.6f, %.6f)\n", user_latitude, user_longitude);
                break;
            case 3:
                findNearestLocation(user_latitude, user_longitude);
                break;
            case 4:
                printf("Exiting the GPS Navigation Simulation. Safe travels!\n");
                exit(0);
            default:
                printf("Invalid command! Please try again.\n");
                break;
        }
    }

    return 0;
}