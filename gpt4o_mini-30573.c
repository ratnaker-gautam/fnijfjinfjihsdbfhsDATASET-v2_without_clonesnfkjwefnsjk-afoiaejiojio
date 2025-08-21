//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_WAYPOINTS 10
#define EARTH_RADIUS 6371.0 // in kilometers

typedef struct {
    char name[20];
    double latitude;
    double longitude;
} Waypoint;

typedef struct {
    Waypoint waypoints[MAX_WAYPOINTS];
    int waypoint_count;
} Route;

void add_waypoint(Route *route, const char *name, double latitude, double longitude) {
    if (route->waypoint_count < MAX_WAYPOINTS) {
        strcpy(route->waypoints[route->waypoint_count].name, name);
        route->waypoints[route->waypoint_count].latitude = latitude;
        route->waypoints[route->waypoint_count].longitude = longitude;
        route->waypoint_count++;
    } else {
        printf("Maximum waypoint limit reached!\n");
    }
}

double to_radians(double degree) {
    return degree * (M_PI / 180.0);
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

void display_route(Route *route) {
    printf("Route:\n");
    for (int i = 0; i < route->waypoint_count; i++) {
        printf("Waypoint %d: %s (Latitude: %.6f, Longitude: %.6f)\n", 
               i + 1, route->waypoints[i].name, 
               route->waypoints[i].latitude, 
               route->waypoints[i].longitude);
    }
}

void navigate(Route *route) {
    for (int i = 0; i < route->waypoint_count - 1; i++) {
        double distance = haversine_distance(
            route->waypoints[i].latitude, 
            route->waypoints[i].longitude, 
            route->waypoints[i + 1].latitude, 
            route->waypoints[i + 1].longitude);
        
        printf("Navigating from %s to %s: Distance = %.2f km\n",
               route->waypoints[i].name, 
               route->waypoints[i + 1].name, 
               distance);

        // Simulate driving toward the waypoint
        printf("Driving...\n");
        for (int j = 0; j < 5; j++) {
            printf("Distance to %s decreases...\n", route->waypoints[i + 1].name);
            sleep(1);
        }
        printf("Arrived at %s.\n", route->waypoints[i + 1].name);
    }
}

int main() {
    Route myRoute;
    myRoute.waypoint_count = 0;
    
    add_waypoint(&myRoute, "Home", 37.7749, -122.4194); // San Francisco
    add_waypoint(&myRoute, "Point A", 34.0522, -118.2437); // Los Angeles
    add_waypoint(&myRoute, "Point B", 36.1699, -115.1398); // Las Vegas
    add_waypoint(&myRoute, "Point C", 38.6270, -90.1994); // St. Louis

    display_route(&myRoute);
    navigate(&myRoute);

    return 0;
}