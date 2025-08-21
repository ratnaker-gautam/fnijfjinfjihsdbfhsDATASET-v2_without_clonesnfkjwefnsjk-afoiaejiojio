//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

// Structure to hold a GPS coordinate
typedef struct {
    double latitude;
    double longitude;
} GPSCoordinate;

// Structure to hold a waypoint
typedef struct {
    char name[50];
    GPSCoordinate location;
} Waypoint;

// Function to calculate distance between two GPS coordinates using Haversine formula
double haversine_distance(GPSCoordinate coord1, GPSCoordinate coord2) {
    const double R = 6371.0; // Radius of Earth in kilometers
    double lat1_rad = coord1.latitude * M_PI / 180.0;
    double lat2_rad = coord2.latitude * M_PI / 180.0;
    double dlat = (coord2.latitude - coord1.latitude) * M_PI / 180.0;
    double dlon = (coord2.longitude - coord1.longitude) * M_PI / 180.0;

    double a = sin(dlat / 2) * sin(dlat / 2) +
               cos(lat1_rad) * cos(lat2_rad) *
               sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    return R * c; // distance in kilometers
}

// Function to display the waypoint information
void display_waypoint(Waypoint waypoint) {
    printf("Waypoint Name: %s\n", waypoint.name);
    printf("Location: (%.6f, %.6f)\n", waypoint.location.latitude, waypoint.location.longitude);
}

// Function to simulate the GPS navigation process
void simulate_navigation(Waypoint waypoints[], int num_waypoints, GPSCoordinate current_location) {
    printf("Starting GPS Navigation...\n");

    for (int i = 0; i < num_waypoints; i++) {
        printf("\nApproaching Waypoint %d:\n", i + 1);
        display_waypoint(waypoints[i]);
        
        double distance = haversine_distance(current_location, waypoints[i].location);
        printf("Distance to waypoint: %.2f km\n", distance);

        // Update current location to next waypoint in a simulated manner
        current_location = waypoints[i].location;
        printf("Updating current location to waypoint %s...\n", waypoints[i].name);
    }

    printf("\nNavigation finished. You have reached your destination.\n");
}

int main() {
    // Define waypoints
    Waypoint waypoints[3];
    
    // Waypoint Data
    strcpy(waypoints[0].name, "Home");
    waypoints[0].location.latitude = 37.7749;
    waypoints[0].location.longitude = -122.4194;

    strcpy(waypoints[1].name, "Work");
    waypoints[1].location.latitude = 37.7849;
    waypoints[1].location.longitude = -122.4094;

    strcpy(waypoints[2].name, "Park");
    waypoints[2].location.latitude = 37.7649;
    waypoints[2].location.longitude = -122.3994;

    // Current location
    GPSCoordinate current_location;
    current_location.latitude = 37.7740; // Starting at a slightly different spot from 'Home'
    current_location.longitude = -122.4200; 

    // Begin navigation simulation
    simulate_navigation(waypoints, 3, current_location);
    
    return 0;
}