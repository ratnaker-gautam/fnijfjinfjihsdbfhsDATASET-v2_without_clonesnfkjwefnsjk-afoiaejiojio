//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the GPS coordinates
typedef struct {
    double latitude;
    double longitude;
} GPS_Coordinates;

// Define the GPS navigation system
typedef struct {
    GPS_Coordinates current_location;
    GPS_Coordinates destination;
    double speed;
    double heading;
} GPS_Navigation_System;

// Initialize the GPS navigation system
void init_gps_navigation_system(GPS_Navigation_System *gps_nav_system, GPS_Coordinates current_location, GPS_Coordinates destination, double speed, double heading) {
    gps_nav_system->current_location = current_location;
    gps_nav_system->destination = destination;
    gps_nav_system->speed = speed;
    gps_nav_system->heading = heading;
}

// Update the GPS navigation system
void update_gps_navigation_system(GPS_Navigation_System *gps_nav_system) {
    // Calculate the distance between the current location and the destination
    double distance = sqrt(pow(gps_nav_system->current_location.latitude - gps_nav_system->destination.latitude, 2) + pow(gps_nav_system->current_location.longitude - gps_nav_system->destination.longitude, 2));

    // Calculate the time to reach the destination
    double time_to_destination = distance / gps_nav_system->speed;

    // Update the current location
    gps_nav_system->current_location.latitude += gps_nav_system->speed * cos(gps_nav_system->heading) * time_to_destination;
    gps_nav_system->current_location.longitude += gps_nav_system->speed * sin(gps_nav_system->heading) * time_to_destination;
}

// Display the GPS navigation system
void display_gps_navigation_system(GPS_Navigation_System *gps_nav_system) {
    printf("Current location: (%.6f, %.6f)\n", gps_nav_system->current_location.latitude, gps_nav_system->current_location.longitude);
    printf("Destination: (%.6f, %.6f)\n", gps_nav_system->destination.latitude, gps_nav_system->destination.longitude);
    printf("Speed: %.2f km/h\n", gps_nav_system->speed);
    printf("Heading: %.2f degrees\n", gps_nav_system->heading);
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Initialize the GPS navigation system
    GPS_Coordinates current_location = {37.785834, -122.406417};
    GPS_Coordinates destination = {37.804363, -122.419418};
    double speed = 50; // km/h
    double heading = 90; // degrees
    GPS_Navigation_System gps_nav_system;
    init_gps_navigation_system(&gps_nav_system, current_location, destination, speed, heading);

    // Update the GPS navigation system
    for (int i = 0; i < 10; i++) {
        update_gps_navigation_system(&gps_nav_system);
    }

    // Display the GPS navigation system
    display_gps_navigation_system(&gps_nav_system);

    return 0;
}