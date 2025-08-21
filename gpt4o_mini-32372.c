//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOCATIONS 10
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float latitude;
    float longitude;
} Location;

Location locations[MAX_LOCATIONS];
int locationCount = 0;

void addLocation(char *name, float latitude, float longitude) {
    if (locationCount >= MAX_LOCATIONS) {
        printf("Location limit reached!\n");
        return;
    }
    strcpy(locations[locationCount].name, name);
    locations[locationCount].latitude = latitude;
    locations[locationCount].longitude = longitude;
    locationCount++;
}

float calculateDistance(float lat1, float lon1, float lat2, float lon2) {
    // Haversine formula to calculate distance
    const float R = 6371.0; // Radius of Earth in kilometers
    float dLat = (lat2 - lat1) * (3.14159265359 / 180);
    float dLon = (lon2 - lon1) * (3.14159265359 / 180);

    float a = sin(dLat / 2) * sin(dLat / 2) +
              cos(lat1 * (3.14159265359 / 180)) * cos(lat2 * (3.14159265359 / 180)) *
              sin(dLon / 2) * sin(dLon / 2);
    float c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return R * c;
}

float estimatedTimeOfArrival(float distance, char mode) {
    // Assuming average speeds in km/h for different modes
    float speed;
    switch (mode) {
        case 'w':
            speed = 5.0; // Walking speed
            break;
        case 'd':
            speed = 60.0; // Driving speed
            break;
        default:
            speed = 10.0; // Default speed
            break;
    }
    return distance / speed; // Time = Distance / Speed
}

void navigateTo(char *startName, char *endName, char mode) {
    Location *start = NULL, *end = NULL;
    for (int i = 0; i < locationCount; i++) {
        if (strcmp(locations[i].name, startName) == 0) {
            start = &locations[i];
        }
        if (strcmp(locations[i].name, endName) == 0) {
            end = &locations[i];
        }
    }

    if (start == NULL || end == NULL) {
        printf("Invalid start or end location.\n");
        return;
    }

    float distance = calculateDistance(start->latitude, start->longitude, end->latitude, end->longitude);
    float eta = estimatedTimeOfArrival(distance, mode);

    printf("Navigating from %s to %s...\n", start->name, end->name);
    printf("Distance: %.2f km\n", distance);
    printf("Estimated Time of Arrival: %.2f hours\n", eta);
}

int main() {
    addLocation("Home", 37.7749, -122.4194); // San Francisco
    addLocation("Work", 37.7849, -122.4094); // A location a bit away
    addLocation("Park", 37.7694, -122.4862); // Golden Gate Park
    addLocation("Coffee Shop", 37.7785, -122.4181); // Near downtown

    char start[MAX_NAME_LENGTH], end[MAX_NAME_LENGTH], modeChar;
    printf("Welcome to the GPS Navigation Simulation!\n");
    printf("Enter your starting location: ");
    scanf("%s", start);
    printf("Enter your destination location: ");
    scanf("%s", end);
    printf("Choose your mode of transportation (w for walking, d for driving): ");
    scanf(" %c", &modeChar);

    navigateTo(start, end, modeChar);

    return 0;
}