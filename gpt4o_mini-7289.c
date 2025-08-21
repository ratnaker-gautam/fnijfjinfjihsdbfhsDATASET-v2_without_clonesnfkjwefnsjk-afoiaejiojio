//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_WAYPOINTS 10
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    double latitude;
    double longitude;
} Waypoint;

typedef struct {
    Waypoint waypoints[MAX_WAYPOINTS];
    int count;
} NavigationSystem;

// Function prototypes
void addWaypoint(NavigationSystem *navSystem, const char *name, double latitude, double longitude);
double calculateDistance(double lat1, double lon1, double lat2, double lon2);
void printDirections(NavigationSystem *navSystem);

int main() {
    NavigationSystem navSystem;
    navSystem.count = 0;

    // Adding sample waypoints
    addWaypoint(&navSystem, "A", 34.0522, -118.2437); // Los Angeles
    addWaypoint(&navSystem, "B", 36.1699, -115.1398); // Las Vegas
    addWaypoint(&navSystem, "C", 37.7749, -122.4194); // San Francisco

    // Print directions
    printDirections(&navSystem);

    return 0;
}

void addWaypoint(NavigationSystem *navSystem, const char *name, double latitude, double longitude) {
    if (navSystem->count < MAX_WAYPOINTS) {
        strncpy(navSystem->waypoints[navSystem->count].name, name, MAX_NAME_LENGTH);
        navSystem->waypoints[navSystem->count].latitude = latitude;
        navSystem->waypoints[navSystem->count].longitude = longitude;
        navSystem->count++;
    } else {
        printf("Error: Maximum waypoints limit reached.\n");
    }
}

double calculateDistance(double lat1, double lon1, double lat2, double lon2) {
    // Haversine formula to calculate the distance between two GPS coordinates
    const double R = 6371.0; // Radius of Earth in kilometers
    double dLat = (lat2 - lat1) * M_PI / 180.0;
    double dLon = (lon2 - lon1) * M_PI / 180.0;

    lat1 = lat1 * M_PI / 180.0;
    lat2 = lat2 * M_PI / 180.0;

    double a = sin(dLat/2) * sin(dLat/2) +
               cos(lat1) * cos(lat2) *
               sin(dLon/2) * sin(dLon/2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    return R * c;
}

void printDirections(NavigationSystem *navSystem) {
    printf("GPS Navigation Directions:\n");
    for (int i = 0; i < navSystem->count - 1; i++) {
        double distance = calculateDistance(
            navSystem->waypoints[i].latitude,
            navSystem->waypoints[i].longitude,
            navSystem->waypoints[i + 1].latitude,
            navSystem->waypoints[i + 1].longitude
        );
        printf("From %s to %s: %.2f km\n",
               navSystem->waypoints[i].name,
               navSystem->waypoints[i + 1].name,
               distance);
    }
}