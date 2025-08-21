//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOCATIONS 5
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float latitude;
    float longitude;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int count;
} GPS;

void initializeGPS(GPS *gps) {
    printf("Welcome to the Cheerful GPS Navigation System!\n");
    gps->count = 0;
}

void addLocation(GPS *gps, const char *name, float latitude, float longitude) {
    if (gps->count < MAX_LOCATIONS) {
        strcpy(gps->locations[gps->count].name, name);
        gps->locations[gps->count].latitude = latitude;
        gps->locations[gps->count].longitude = longitude;
        gps->count++;
        printf("Hooray! Location '%s' added to the GPS.\n", name);
    } else {
        printf("Oops! Can't add more locations. Max limit reached!\n");
    }
}

void displayLocations(const GPS *gps) {
    printf("Here are your saved locations:\n");
    for (int i = 0; i < gps->count; i++) {
        printf("Location %d: %s (Lat: %.4f, Long: %.4f)\n", 
               i + 1, gps->locations[i].name, 
               gps->locations[i].latitude, gps->locations[i].longitude);
    }
}

void navigateTo(const GPS *gps, int index) {
    if (index < 0 || index >= gps->count) {
        printf("Yikes! Location index out of bounds!\n");
        return;
    }
    printf("Navigating to: %s...\n", gps->locations[index].name);
    printf("Latitude: %.4f, Longitude: %.4f\n", 
           gps->locations[index].latitude, 
           gps->locations[index].longitude);
    printf("Happy travels to %s!\n", gps->locations[index].name);
}

int main() {
    GPS myGPS;
    initializeGPS(&myGPS);

    addLocation(&myGPS, "Central Park", 40.785091, -73.968285);
    addLocation(&myGPS, "Statue of Liberty", 40.689247, -74.044502);
    addLocation(&myGPS, "Times Square", 40.7580, -73.9855);
    addLocation(&myGPS, "Boston Common", 42.3546, -71.0656);
    addLocation(&myGPS, "Golden Gate Bridge", 37.8199, -122.4783);

    displayLocations(&myGPS);

    int choice;
    printf("Enter a location number to navigate: ");
    scanf("%d", &choice);
    navigateTo(&myGPS, choice - 1);

    printf("Thank you for using the Cheerful GPS Navigation System! 🌟\n");
    return 0;
}