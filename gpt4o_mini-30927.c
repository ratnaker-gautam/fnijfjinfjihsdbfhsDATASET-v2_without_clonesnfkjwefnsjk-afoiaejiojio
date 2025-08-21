//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LOCATIONS 10
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    double latitude; // In degrees
    double longitude; // In degrees
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int count;
} GPSNavigator;

void initializeNavigator(GPSNavigator* navigator);
void addLocation(GPSNavigator* navigator, const char* name, double latitude, double longitude);
double calculateDistance(double lat1, double lon1, double lat2, double lon2);
void displayLocations(const GPSNavigator* navigator);
void navigate(GPSNavigator* navigator, const char* startLocation, const char* endLocation);

int main() {
    GPSNavigator navigator;

    initializeNavigator(&navigator);
    
    // Adding sample locations
    addLocation(&navigator, "Home", 40.7128, -74.0060); // New York City
    addLocation(&navigator, "School", 34.0522, -118.2437); // Los Angeles
    addLocation(&navigator, "Office", 37.7749, -122.4194); // San Francisco
    addLocation(&navigator, "Park", 41.8781, -87.6298); // Chicago

    displayLocations(&navigator);
    
    char start[MAX_NAME_LENGTH], end[MAX_NAME_LENGTH];
    printf("\nEnter your starting location: ");
    fgets(start, MAX_NAME_LENGTH, stdin);
    start[strcspn(start, "\n")] = 0; // Removing newline character

    printf("Enter your destination location: ");
    fgets(end, MAX_NAME_LENGTH, stdin);
    end[strcspn(end, "\n")] = 0; // Removing newline character

    navigate(&navigator, start, end);

    return 0;
}

void initializeNavigator(GPSNavigator* navigator) {
    navigator->count = 0;
}

void addLocation(GPSNavigator* navigator, const char* name, double latitude, double longitude) {
    if (navigator->count < MAX_LOCATIONS) {
        strncpy(navigator->locations[navigator->count].name, name, MAX_NAME_LENGTH);
        navigator->locations[navigator->count].latitude = latitude;
        navigator->locations[navigator->count].longitude = longitude;
        navigator->count++;
        printf("Added location: %s\n", name);
    } else {
        printf("Location storage is full!\n");
    }
}

double calculateDistance(double lat1, double lon1, double lat2, double lon2) {
    // Using Haversine formula to calculate the distance between two points on the Earth
    const double R = 6371.0; // Earth's radius in kilometers
    double lat1Rad = lat1 * M_PI / 180.0;
    double lat2Rad = lat2 * M_PI / 180.0;
    double dLat = (lat2 - lat1) * M_PI / 180.0;
    double dLon = (lon2 - lon1) * M_PI / 180.0;

    double a = sin(dLat / 2) * sin(dLat / 2) + cos(lat1Rad) * cos(lat2Rad) * sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    return R * c; // Distance in kilometers
}

void displayLocations(const GPSNavigator* navigator) {
    printf("\nAvailable Locations:\n");
    for (int i = 0; i < navigator->count; i++) {
        printf("%d. %s (Lat: %.4f, Lon: %.4f)\n", i + 1, navigator->locations[i].name, 
               navigator->locations[i].latitude, navigator->locations[i].longitude);
    }
}

void navigate(GPSNavigator* navigator, const char* startLocation, const char* endLocation) {
    Location* start = NULL;
    Location* end = NULL;

    for (int i = 0; i < navigator->count; i++) {
        if (strcmp(navigator->locations[i].name, startLocation) == 0) {
            start = &navigator->locations[i];
        }
        if (strcmp(navigator->locations[i].name, endLocation) == 0) {
            end = &navigator->locations[i];
        }
    }

    if (start != NULL && end != NULL) {
        double distance = calculateDistance(start->latitude, start->longitude, end->latitude, end->longitude);
        printf("\nNavigating from %s to %s...\n", start->name, end->name);
        printf("Distance: %.2f km\n", distance);
    } else {
        printf("One of the locations was not found! Please check your input.\n");
    }
}