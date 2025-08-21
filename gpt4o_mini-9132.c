//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#define EARTH_RADIUS 6371.0 // Radius of the Earth in kilometers
#define MAX_LOCATIONS 10

typedef struct {
    char name[50];
    double latitude; // in degrees
    double longitude; // in degrees
} Location;

double degreesToRadians(double degrees) {
    return degrees * (M_PI / 180.0);
}

double calculateDistance(Location loc1, Location loc2) {
    double lat1 = degreesToRadians(loc1.latitude);
    double lat2 = degreesToRadians(loc2.latitude);
    double dlon = degreesToRadians(loc2.longitude - loc1.longitude);
    double dlat = degreesToRadians(loc2.latitude - loc1.latitude);

    double a = sin(dlat / 2) * sin(dlat / 2) +
               cos(lat1) * cos(lat2) *
               sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    return EARTH_RADIUS * c; // Distance in kilometers
}

void displayLocations(Location locations[], int count) {
    printf("Available Locations:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s (Lat: %.6f, Lon: %.6f)\n", i + 1, locations[i].name, locations[i].latitude, locations[i].longitude);
    }
}

void navigate(Location currentLocation, Location destination) {
    printf("Starting navigation from %s to %s...\n", currentLocation.name, destination.name);
    double distance = calculateDistance(currentLocation, destination);
    printf("The distance to your destination is: %.2f km.\n", distance);
    printf("Drive safely and enjoy the journey!\n");
}

int main() {
    Location locations[MAX_LOCATIONS] = {
        {"Home", 37.7749, -122.4194}, // San Francisco
        {"Office", 37.3382, -121.8863}, // San Jose
        {"Park", 37.8044, -122.2711}, // Oakland
        {"Mall", 37.6872, -122.4702}, // Fremont
        {"Restaurant", 37.4848, -122.1472}, // Redwood City
        {"Airport", 37.6213, -122.3790}, // SFO
        {"Library", 37.4419, -122.1430}, // Palo Alto
        {"Beach", 37.7599, -122.5083}, // Ocean Beach
        {"Stadium", 37.4785, -122.1945}, // Oakland Coliseum
        {"Museum", 37.8024, -122.4058} // SF Museum of Modern Art
    };
    
    int locationCount = 10;
    int start, end;

    printf("Welcome to the GPS Navigation Simulation!\n");
    displayLocations(locations, locationCount);
    
    printf("Select your starting location (1-%d): ", locationCount);
    scanf("%d", &start);
    
    printf("Select your destination location (1-%d): ", locationCount);
    scanf("%d", &end);
    
    if (start < 1 || start > locationCount || end < 1 || end > locationCount || start == end) {
        printf("Invalid selection! Please run the simulation again.\n");
        return 1;
    }
    
    navigate(locations[start - 1], locations[end - 1]);

    printf("Thank you for using the GPS Navigation Simulation!\n");
    return 0;
}