//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>
#include <unistd.h>

#define MAX_WAYPOINTS 100
#define EARTH_RADIUS 6371e3  // Earth's radius in meters

typedef struct {
    char name[50];
    double latitude; // in degrees
    double longitude; // in degrees
} Waypoint;

typedef struct {
    Waypoint waypoints[MAX_WAYPOINTS];
    int count;
    double current_latitude;
    double current_longitude;
} NavigationSystem;

void init_navigation_system(NavigationSystem *nav) {
    nav->count = 0;
    nav->current_latitude = 0.0;
    nav->current_longitude = 0.0;
}

void add_waypoint(NavigationSystem *nav, const char *name, double lat, double lon) {
    if (nav->count < MAX_WAYPOINTS) {
        strncpy(nav->waypoints[nav->count].name, name, sizeof(nav->waypoints[nav->count].name) - 1);
        nav->waypoints[nav->count].latitude = lat;
        nav->waypoints[nav->count].longitude = lon;
        nav->count++;
    } else {
        printf("Max waypoints reached, cannot add more!\n");
    }
}

double to_radians(double degree) {
    return degree * (M_PI / 180);
}

double calculate_distance(double lat1, double lon1, double lat2, double lon2) {
    double phi1 = to_radians(lat1);
    double phi2 = to_radians(lat2);
    double delta_phi = to_radians(lat2 - lat1);
    double delta_lambda = to_radians(lon2 - lon1);

    double a = sin(delta_phi / 2) * sin(delta_phi / 2) + 
               cos(phi1) * cos(phi2) * 
               sin(delta_lambda / 2) * sin(delta_lambda / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    return EARTH_RADIUS * c; // returns distance in meters
}

void update_location(NavigationSystem *nav, double lat, double lon) {
    nav->current_latitude = lat;
    nav->current_longitude = lon;
}

void show_nearest_waypoint(NavigationSystem *nav) {
    if (nav->count == 0) {
        printf("No waypoints available!\n");
        return;
    }

    double min_distance = -1;
    int nearest_idx = -1;

    for (int i = 0; i < nav->count; i++) {
        double distance = calculate_distance(nav->current_latitude, nav->current_longitude,
                                             nav->waypoints[i].latitude, nav->waypoints[i].longitude);
        if (min_distance == -1 || distance < min_distance) {
            min_distance = distance;
            nearest_idx = i;
        }
    }

    printf("Nearest waypoint: %s at distance: %.2f meters\n",
           nav->waypoints[nearest_idx].name, min_distance);
}

void display_waypoints(NavigationSystem *nav) {
    printf("Waypoints List:\n");
    for (int i = 0; i < nav->count; i++) {
        printf("%d: %s (%.6f, %.6f)\n", i + 1, nav->waypoints[i].name,
               nav->waypoints[i].latitude, nav->waypoints[i].longitude);
    }
}

void simulated_gps_navigation(NavigationSystem *nav) {
    double lat, lon;
    while (true) {
        printf("Enter your current location (latitude longitude, or -1 -1 to exit): ");
        scanf("%lf %lf", &lat, &lon);
        if (lat == -1 && lon == -1) {
            break;
        }
        
        update_location(nav, lat, lon);
        show_nearest_waypoint(nav);
    }
}

int main() {
    NavigationSystem nav;
    init_navigation_system(&nav);

    add_waypoint(&nav, "Point A", 34.052235, -118.243683);
    add_waypoint(&nav, "Point B", 40.712776, -74.005974);
    add_waypoint(&nav, "Point C", 51.507351, -0.127758);
    add_waypoint(&nav, "Point D", 34.052235, -118.243683);
    
    display_waypoints(&nav);
    
    simulated_gps_navigation(&nav);
    
    return 0;
}