//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_WAYPOINTS 100
#define EARTH_RADIUS 6371.0 // in kilometers

typedef struct {
    char name[50];
    double latitude;
    double longitude;
} Waypoint;

typedef struct {
    Waypoint waypoints[MAX_WAYPOINTS];
    int count;
} Route;

void init_route(Route* route) {
    route->count = 0;
}

void add_waypoint(Route* route, const char* name, double latitude, double longitude) {
    if (route->count < MAX_WAYPOINTS) {
        strncpy(route->waypoints[route->count].name, name, sizeof(route->waypoints[route->count].name) - 1);
        route->waypoints[route->count].latitude = latitude;
        route->waypoints[route->count].longitude = longitude;
        route->count++;
    } else {
        printf("Route is full! Cannot add more waypoints.\n");
    }
}

double to_radians(double degrees) {
    return degrees * M_PI / 180.0;
}

double haversine_distance(double lat1, double lon1, double lat2, double lon2) {
    double dlat = to_radians(lat2 - lat1);
    double dlon = to_radians(lon2 - lon1);
    double a = sin(dlat / 2) * sin(dlat / 2) +
               cos(to_radians(lat1)) * cos(to_radians(lat2)) *
               sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return EARTH_RADIUS * c;
}

void navigate(Route* route) {
    if (route->count == 0) {
        printf("No waypoints to navigate!\n");
        return;
    }

    for (int i = 0; i < route->count; i++) {
        printf("Navigating to waypoint: %s\n", route->waypoints[i].name);
        if (i > 0) {
            double distance = haversine_distance(
                route->waypoints[i - 1].latitude, route->waypoints[i - 1].longitude,
                route->waypoints[i].latitude, route->waypoints[i].longitude);
            printf("Distance from previous waypoint: %.2f km\n", distance);
        }
        printf("Arrived at %s (Lat: %.6f, Lon: %.6f)\n", 
               route->waypoints[i].name,
               route->waypoints[i].latitude,
               route->waypoints[i].longitude);
    }
}

void display_route(Route* route) {
    printf("Total Waypoints: %d\n", route->count);
    for (int i = 0; i < route->count; i++) {
        printf("%d: %s (Lat: %.6f, Lon: %.6f)\n", 
               i + 1,
               route->waypoints[i].name,
               route->waypoints[i].latitude,
               route->waypoints[i].longitude);
    }
}

int main() {
    Route route;
    init_route(&route);

    add_waypoint(&route, "Start Point", 40.748817, -73.985428); // New York, NY
    add_waypoint(&route, "Los Angeles", 34.052235, -118.243683); // Los Angeles, CA
    add_waypoint(&route, "Chicago", 41.878113, -87.629799); // Chicago, IL

    display_route(&route);
    printf("\nStarting Navigation...\n");
    navigate(&route);

    return 0;
}