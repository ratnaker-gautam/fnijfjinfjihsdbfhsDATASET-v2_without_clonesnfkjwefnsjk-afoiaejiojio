//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_POINTS 100
#define EARTH_RADIUS 6371.0 // Earth's radius in kilometers
#define PI 3.14159265358979323846

typedef struct {
    char name[50];
    double latitude;
    double longitude;
} Location;

typedef struct {
    Location locations[MAX_POINTS];
    int count;
} GPSNavigator;

void initNavigator(GPSNavigator* nav) {
    nav->count = 0;
}

void addLocation(GPSNavigator* nav, const char* name, double lat, double lon) {
    if (nav->count < MAX_POINTS) {
        strncpy(nav->locations[nav->count].name, name, sizeof(nav->locations[nav->count].name) - 1);
        nav->locations[nav->count].latitude = lat;
        nav->locations[nav->count].longitude = lon;
        nav->count++;
    } else {
        printf("Cannot add more locations, maximum reached!\n");
    }
}

double toRadians(double degrees) {
    return degrees * (PI / 180.0);
}

double calculateDistance(Location a, Location b) {
    double lat1 = toRadians(a.latitude);
    double lat2 = toRadians(b.latitude);
    double dlat = toRadians(b.latitude - a.latitude);
    double dlon = toRadians(b.longitude - a.longitude);

    double a_val = sin(dlat / 2) * sin(dlat / 2) +
                   cos(lat1) * cos(lat2) *
                   sin(dlon / 2) * sin(dlon / 2);
    double c_val = 2 * atan2(sqrt(a_val), sqrt(1 - a_val));

    return EARTH_RADIUS * c_val; // Distance in kilometers
}

void findNearestLocation(GPSNavigator* nav, double lat, double lon) {
    if (nav->count == 0) {
        printf("No locations available to search from.\n");
        return;
    }

    Location currentLocation = { "Current Location", lat, lon };
    double minDistance = calculateDistance(currentLocation, nav->locations[0]);
    Location nearestLocation = nav->locations[0];

    for (int i = 1; i < nav->count; i++) {
        double distance = calculateDistance(currentLocation, nav->locations[i]);
        if (distance < minDistance) {
            minDistance = distance;
            nearestLocation = nav->locations[i];
        }
    }

    printf("Nearest Location:\n");
    printf("Name: %s\n", nearestLocation.name);
    printf("Distance: %.2f km\n", minDistance);
}

void displayLocations(GPSNavigator* nav) {
    if (nav->count == 0) {
        printf("No locations added yet.\n");
        return;
    }

    printf("Available Locations:\n");
    for (int i = 0; i < nav->count; i++) {
        printf("%d. %s (Lat: %.6f, Lon: %.6f)\n", i + 1, nav->locations[i].name,
               nav->locations[i].latitude, nav->locations[i].longitude);
    }
}

int main() {
    GPSNavigator myNavigator;
    initNavigator(&myNavigator);
    
    addLocation(&myNavigator, "Eiffel Tower", 48.858844, 2.294351);
    addLocation(&myNavigator, "Statue of Liberty", 40.689247, -74.044502);
    addLocation(&myNavigator, "Great Wall of China", 40.431908, 116.570374);
    addLocation(&myNavigator, "Machu Picchu", -13.163068, -72.544962);
    
    printf("GPS Navigation Simulation\n");
    char command[20];

    while (1) {
        printf("\nCommands: display, nearest <lat> <lon>, exit\n");
        printf("Enter command: ");
        scanf("%s", command);
        
        if (strcmp(command, "display") == 0) {
            displayLocations(&myNavigator);
        } else if (strcmp(command, "nearest") == 0) {
            double lat, lon;
            if (scanf("%lf %lf", &lat, &lon) == 2) {
                findNearestLocation(&myNavigator, lat, lon);
            } else {
                printf("Invalid coordinates. Please enter latitude and longitude.\n");
                while(getchar() != '\n'); // Clear input buffer
            }
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting GPS Navigation...\n");
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }
    }

    return 0;
}