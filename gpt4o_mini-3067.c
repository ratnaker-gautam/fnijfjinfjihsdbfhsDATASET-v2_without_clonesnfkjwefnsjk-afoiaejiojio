//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: high level of detail
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAYPOINTS 10
#define EARTH_RADIUS 6371.0 // Radius of Earth in kilometers

typedef struct {
    char name[30];
    double latitude;
    double longitude;
} Waypoint;

typedef struct {
    Waypoint waypoints[MAX_WAYPOINTS];
    int waypoint_count;
} GPS_Navigation;

double toRadians(double degree) {
    return degree * (M_PI / 180.0);
}

double calculateDistance(Waypoint w1, Waypoint w2) {
    double lat1 = toRadians(w1.latitude);
    double lat2 = toRadians(w2.latitude);
    double lon1 = toRadians(w1.longitude);
    double lon2 = toRadians(w2.longitude);
    
    double dlat = lat2 - lat1;
    double dlon = lon2 - lon1;

    double a = pow(sin(dlat / 2), 2) + cos(lat1) * cos(lat2) * pow(sin(dlon / 2), 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    
    return EARTH_RADIUS * c; // Returns distance in kilometers
}

void initializeGPS(GPS_Navigation *gps) {
    gps->waypoint_count = 0;
}

void addWaypoint(GPS_Navigation *gps, char *name, double latitude, double longitude) {
    if (gps->waypoint_count < MAX_WAYPOINTS) {
        strcpy(gps->waypoints[gps->waypoint_count].name, name);
        gps->waypoints[gps->waypoint_count].latitude = latitude;
        gps->waypoints[gps->waypoint_count].longitude = longitude;
        gps->waypoint_count++;
    } else {
        printf("Maximum waypoint limit reached!\n");
    }
}

void displayWaypoints(GPS_Navigation *gps) {
    printf("Waypoints:\n");
    for (int i = 0; i < gps->waypoint_count; i++) {
        printf("%d: %s (Lat: %.6f, Lon: %.6f)\n", i + 1, gps->waypoints[i].name,
               gps->waypoints[i].latitude, gps->waypoints[i].longitude);
    }
}

void navigate(GPS_Navigation *gps) {
    if (gps->waypoint_count == 0) {
        printf("No waypoints available for navigation.\n");
        return;
    }

    for (int i = 0; i < gps->waypoint_count - 1; i++) {
        Waypoint current = gps->waypoints[i];
        Waypoint next = gps->waypoints[i + 1];

        double distance = calculateDistance(current, next);
        printf("Navigating from %s to %s...\n", current.name, next.name);
        printf("Distance to next waypoint: %.2f km\n", distance);
    }
    printf("Reached destination: %s\n", gps->waypoints[gps->waypoint_count - 1].name);
}

int main() {
    GPS_Navigation gps;
    initializeGPS(&gps);

    addWaypoint(&gps, "Start Point", 37.7749, -122.4194); // San Francisco
    addWaypoint(&gps, "Mid Point", 34.0522, -118.2437);   // Los Angeles
    addWaypoint(&gps, "End Point", 36.1699, -115.1398);    // Las Vegas

    displayWaypoints(&gps);
    navigate(&gps);

    return 0;
}