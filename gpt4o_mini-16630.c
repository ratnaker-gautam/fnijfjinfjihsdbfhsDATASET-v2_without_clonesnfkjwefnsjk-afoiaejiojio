//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_LOCATIONS 10
#define EARTH_RADIUS 6371 // in kilometers

typedef struct {
    char name[50];
    double latitude;
    double longitude;
} Location;

Location locations[MAX_LOCATIONS];
int locationCount = 0;

void addLocation(const char* name, double latitude, double longitude) {
    if (locationCount < MAX_LOCATIONS) {
        strcpy(locations[locationCount].name, name);
        locations[locationCount].latitude = latitude;
        locations[locationCount].longitude = longitude;
        locationCount++;
    } else {
        printf("Location list full.\n");
    }
}

double toRadians(double degree) {
    return degree * (M_PI / 180.0);
}

double calculateDistance(double lat1, double lon1, double lat2, double lon2) {
    double delta_lat = toRadians(lat2 - lat1);
    double delta_lon = toRadians(lon2 - lon1);
    
    lat1 = toRadians(lat1);
    lat2 = toRadians(lat2);
    
    double a = sin(delta_lat / 2) * sin(delta_lat / 2) +
               cos(lat1) * cos(lat2) * 
               sin(delta_lon / 2) * sin(delta_lon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    
    return EARTH_RADIUS * c;
}

void findNearestLocation(double userLat, double userLon) {
    double minDistance = -1;
    int nearestIndex = -1;

    for (int i = 0; i < locationCount; i++) {
        double distance = calculateDistance(userLat, userLon, locations[i].latitude, locations[i].longitude);
        printf("Distance to %s: %.2f km\n", locations[i].name, distance);
        
        if (minDistance == -1 || distance < minDistance) {
            minDistance = distance;
            nearestIndex = i;
        }
    }

    if (nearestIndex != -1) {
        printf("The nearest location is %s, which is %.2f km away.\n", locations[nearestIndex].name, minDistance);
    }
}

void displayLocations() {
    printf("Available Locations:\n");
    for (int i = 0; i < locationCount; i++) {
        printf("%d. %s (Lat: %.6f, Lon: %.6f)\n", i + 1, locations[i].name, locations[i].latitude, locations[i].longitude);
    }
}

int main() {
    addLocation("Eiffel Tower", 48.8588443, 2.2943506);
    addLocation("Statue of Liberty", 40.689247, -74.044502);
    addLocation("Great Wall of China", 40.4319077, 116.5703749);
    addLocation("Machu Picchu", -13.163141, -72.544962);
    addLocation("Sydney Opera House", -33.856784, 151.215297);
    addLocation("Colosseum", 41.890251, 12.492373);
    addLocation("Taj Mahal", 27.175015, 78.042155);
    addLocation("Santorini", 36.3932, 25.4615);
    addLocation("Mount Fuji", 35.3606, 138.7274);
    addLocation("Stonehenge", 51.1789, -1.8262);

    double userLat, userLon;
    printf("Enter your current latitude: ");
    scanf("%lf", &userLat);
    printf("Enter your current longitude: ");
    scanf("%lf", &userLon);

    displayLocations();
    findNearestLocation(userLat, userLon);

    printf("\nThank you for using the mind-bending GPS Navigation Simulation!\n");
    return 0;
}