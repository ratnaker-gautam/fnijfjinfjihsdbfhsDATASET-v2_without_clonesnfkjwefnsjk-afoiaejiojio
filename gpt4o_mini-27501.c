//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <unistd.h>

#define MAX_WAYPOINTS 100
#define EARTH_RADIUS 6371.0 // Earth radius in kilometers

typedef struct {
    char name[50];
    double latitude;
    double longitude;
} Waypoint;

Waypoint waypoints[MAX_WAYPOINTS];
int waypointCount = 0;

void addWaypoint(const char *name, double latitude, double longitude) {
    if(waypointCount >= MAX_WAYPOINTS) {
        printf("Maximum number of waypoints reached.\n");
        return;
    }
    strncpy(waypoints[waypointCount].name, name, 50);
    waypoints[waypointCount].latitude = latitude;
    waypoints[waypointCount].longitude = longitude;
    waypointCount++;
    printf("Waypoint %s added at (%.6f, %.6f)\n", name, latitude, longitude);
}

double deg2rad(double degrees) {
    return degrees * (M_PI / 180.0);
}

double distance(double lat1, double lon1, double lat2, double lon2) {
    double dLat = deg2rad(lat2 - lat1);
    double dLon = deg2rad(lon2 - lon1);
    lat1 = deg2rad(lat1);
    lat2 = deg2rad(lat2);
    
    double a = sin(dLat/2) * sin(dLat/2) +
               cos(lat1) * cos(lat2) *
               sin(dLon/2) * sin(dLon/2);
    double c = 2 * atan2(sqrt(a), sqrt(1-a));
    return EARTH_RADIUS * c; // Distance in kilometers
}

void navigate(double currentLat, double currentLon) {
    printf("\nCurrent Location: (%.6f, %.6f)\n", currentLat, currentLon);
    printf("Navigating to waypoints...\n");
    
    for(int i = 0; i < waypointCount; i++) {
        double dist = distance(currentLat, currentLon, waypoints[i].latitude, waypoints[i].longitude);
        printf("Distance to '%s': %.2f km\n", waypoints[i].name, dist);
    }
}

void displayWaypoints() {
    printf("\nWaypoints:\n");
    for(int i = 0; i < waypointCount; i++) {
        printf("%d: %s (%.6f, %.6f)\n", i + 1, waypoints[i].name, waypoints[i].latitude, waypoints[i].longitude);
    }
}

void runSimulation() {
    double currentLat = 0.0, currentLon = 0.0;

    addWaypoint("Home", 37.7749, -122.4194);
    addWaypoint("Office", 37.7967, -122.4058);
    addWaypoint("Park", 37.7694, -122.4862);

    char command[20];

    while(1) {
        printf("\nEnter command (navigate/display/exit): ");
        scanf("%s", command);

        if(strcmp(command, "navigate") == 0) {
            navigate(currentLat, currentLon);
        } else if(strcmp(command, "display") == 0) {
            displayWaypoints();
        } else if(strcmp(command, "exit") == 0) {
            printf("Exiting simulation. Safe travels!\n");
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }

        printf("Update current location (lat lon) or type 'skip': ");
        if(scanf("%lf %lf", &currentLat, &currentLon) != 2) {
            printf("Location skipped.\n");
            while(getchar() != '\n'); // Clear input buffer
        }
    }
}

int main() {
    printf("Welcome to the GPS Navigation Simulation!\n");
    runSimulation();
    return 0;
}