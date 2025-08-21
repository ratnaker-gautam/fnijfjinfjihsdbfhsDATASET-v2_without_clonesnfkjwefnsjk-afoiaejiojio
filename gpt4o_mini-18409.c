//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOCATIONS 10
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float latitude;
    float longitude;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int count;
} GPSNavigator;

void initGPS(GPSNavigator* navigator) {
    navigator->count = 0;
}

void addLocation(GPSNavigator* navigator, const char* name, float latitude, float longitude) {
    if (navigator->count < MAX_LOCATIONS) {
        strncpy(navigator->locations[navigator->count].name, name, MAX_NAME_LENGTH);
        navigator->locations[navigator->count].latitude = latitude;
        navigator->locations[navigator->count].longitude = longitude;
        navigator->count++;
    } else {
        printf("Location database full!\n");
    }
}

void displayLocations(const GPSNavigator* navigator) {
    printf("Stored Locations:\n");
    for (int i = 0; i < navigator->count; i++) {
        printf("%d: %s (Lat: %.6f, Lon: %.6f)\n",
               i + 1, navigator->locations[i].name,
               navigator->locations[i].latitude,
               navigator->locations[i].longitude);
    }
}

void findLocation(const GPSNavigator* navigator, const char* name) {
    for (int i = 0; i < navigator->count; i++) {
        if (strcmp(navigator->locations[i].name, name) == 0) {
            printf("Found Location: %s (Lat: %.6f, Lon: %.6f)\n",
                   navigator->locations[i].name,
                   navigator->locations[i].latitude,
                   navigator->locations[i].longitude);
            return;
        }
    }
    printf("Location '%s' not found!\n", name);
}

float calculateDistance(float lat1, float lon1, float lat2, float lon2) {
    // Haversine formula to calculate the distance between two points
    float dLat = (lat2 - lat1) * (3.14159 / 180.0);
    float dLon = (lon2 - lon1) * (3.14159 / 180.0);

    lat1 = lat1 * (3.14159 / 180.0);
    lat2 = lat2 * (3.14159 / 180.0);

    float a = sin(dLat / 2) * sin(dLat / 2) +
              cos(lat1) * cos(lat2) *
              sin(dLon / 2) * sin(dLon / 2);
    float c = 2 * atan2(sqrt(a), sqrt(1 - a));
    float R = 6371; // Radius of Earth in kilometers
    return R * c; // Distance in kilometers
}

void displayRoute(const GPSNavigator* navigator, const char* startName, const char* endName) {
    Location start, end;
    int startIndex = -1, endIndex = -1;
    
    for (int i = 0; i < navigator->count; i++) {
        if (strcmp(navigator->locations[i].name, startName) == 0) {
            start = navigator->locations[i];
            startIndex = i;
        }
        if (strcmp(navigator->locations[i].name, endName) == 0) {
            end = navigator->locations[i];
            endIndex = i;
        }
    }

    if (startIndex == -1 || endIndex == -1) {
        printf("One of the locations not found.\n");
        return;
    }

    float distance = calculateDistance(start.latitude, start.longitude,
                                        end.latitude, end.longitude);
    printf("Route from %s to %s:\n", start.name, end.name);
    printf("Distance: %.2f km\n", distance);
}

int main() {
    GPSNavigator navigator;
    initGPS(&navigator);

    // Adding some locations
    addLocation(&navigator, "Home", 40.712776, -74.005974);
    addLocation(&navigator, "Office", 34.052235, -118.243683);
    addLocation(&navigator, "Park", 37.774929, -122.419418);
    addLocation(&navigator, "Library", 51.507351, -0.127758);
    
    // Displaying current stored locations
    displayLocations(&navigator);
    
    // Finding specific location
    findLocation(&navigator, "Office");
    findLocation(&navigator, "Beach");

    // Displaying route and calculating distance
    displayRoute(&navigator, "Home", "Office");
    displayRoute(&navigator, "Library", "Park");

    return 0;
}