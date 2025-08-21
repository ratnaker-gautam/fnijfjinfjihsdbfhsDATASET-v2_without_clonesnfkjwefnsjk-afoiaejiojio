//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOCATIONS 100
#define NAME_LENGTH 50
#define BUFFER_SIZE 256

typedef struct {
    char name[NAME_LENGTH];
    double latitude;
    double longitude;
} Location;

typedef struct {
    Location locations[MAX_LOCATIONS];
    int count;
} GPSNavigator;

// Function prototypes
void initializeNavigator(GPSNavigator *navigator);
void addLocation(GPSNavigator *navigator, const char *name, double latitude, double longitude);
void findNearestLocation(const GPSNavigator *navigator, double currentLatitude, double currentLongitude);
void displayLocations(const GPSNavigator *navigator);
double calculateDistance(double lat1, double lon1, double lat2, double lon2);
void clearBuffer();

int main() {
    GPSNavigator navigator;
    initializeNavigator(&navigator);

    // Sample locations
    addLocation(&navigator, "Library", 34.0522, -118.2437);
    addLocation(&navigator, "Coffee Shop", 34.0525, -118.2460);
    addLocation(&navigator, "Grocery Store", 34.0540, -118.2456);

    int choice;
    double currentLatitude, currentLongitude;

    do {
        printf("\nGPS Navigation Simulator\n");
        printf("1. Add Location\n");
        printf("2. Find Nearest Location\n");
        printf("3. Display Locations\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        clearBuffer();

        switch (choice) {
            case 1: {
                char name[NAME_LENGTH];
                double latitude, longitude;

                printf("Enter location name: ");
                fgets(name, NAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = 0; // Remove newline

                printf("Enter latitude: ");
                scanf("%lf", &latitude);
                printf("Enter longitude: ");
                scanf("%lf", &longitude);
                clearBuffer();

                addLocation(&navigator, name, latitude, longitude);
                printf("Location added successfully!\n");
                break;
            }
            case 2:
                printf("Enter your current latitude: ");
                scanf("%lf", &currentLatitude);
                printf("Enter your current longitude: ");
                scanf("%lf", &currentLongitude);
                clearBuffer();

                findNearestLocation(&navigator, currentLatitude, currentLongitude);
                break;
            case 3:
                displayLocations(&navigator);
                break;
            case 4:
                printf("Exiting program. Safe travels!\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
        }
    } while (choice != 4);

    return 0;
}

void initializeNavigator(GPSNavigator *navigator) {
    navigator->count = 0;
}

void addLocation(GPSNavigator *navigator, const char *name, double latitude, double longitude) {
    if (navigator->count < MAX_LOCATIONS) {
        strncpy(navigator->locations[navigator->count].name, name, NAME_LENGTH);
        navigator->locations[navigator->count].latitude = latitude;
        navigator->locations[navigator->count].longitude = longitude;
        navigator->count++;
    } else {
        printf("Unable to add location: maximum capacity reached.\n");
    }
}

void findNearestLocation(const GPSNavigator *navigator, double currentLatitude, double currentLongitude) {
    if (navigator->count == 0) {
        printf("No locations available.\n");
        return;
    }

    int nearestIndex = -1;
    double minDistance = 1e9; // Set a high initial distance

    for (int i = 0; i < navigator->count; i++) {
        double distance = calculateDistance(currentLatitude, currentLongitude,
                                            navigator->locations[i].latitude, 
                                            navigator->locations[i].longitude);
        if (distance < minDistance) {
            minDistance = distance;
            nearestIndex = i;
        }
    }

    if (nearestIndex != -1) {
        printf("Nearest Location: %s (Distance: %.2f km)\n",
               navigator->locations[nearestIndex].name, minDistance);
    }
}

void displayLocations(const GPSNavigator *navigator) {
    if (navigator->count == 0) {
        printf("No locations available.\n");
        return;
    }

    printf("Available Locations:\n");
    for (int i = 0; i < navigator->count; i++) {
        printf("%s - Latitude: %.4f, Longitude: %.4f\n", 
               navigator->locations[i].name, 
               navigator->locations[i].latitude, 
               navigator->locations[i].longitude);
    }
}

double calculateDistance(double lat1, double lon1, double lat2, double lon2) {
    // Haversine formula implementation
    const double R = 6371.0; // Earth radius in kilometers

    double dLat = (lat2 - lat1) * (3.14159265358979323846 / 180.0);
    double dLon = (lon2 - lon1) * (3.14159265358979323846 / 180.0);
    
    lat1 = lat1 * (3.14159265358979323846 / 180.0);
    lat2 = lat2 * (3.14159265358979323846 / 180.0);
    
    double a = sin(dLat/2) * sin(dLat/2) +
               cos(lat1) * cos(lat2) * 
               sin(dLon/2) * sin(dLon/2); 
    double c = 2 * atan2(sqrt(a), sqrt(1-a)); 
    double distance = R * c; // Result in kilometers
    return distance;
}

void clearBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}