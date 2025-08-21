//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Earth's radius in kilometers
#define EARTH_RADIUS 6371

// Degree to radian conversion factor
#define DEG_TO_RAD (M_PI / 180.0)

// Radian to degree conversion factor
#define RAD_TO_DEG (180.0 / M_PI)

// Structure to represent a GPS coordinate
typedef struct {
    double latitude;
    double longitude;
} gps_coordinate;

// Function to calculate the distance between two GPS coordinates
double calculate_distance(gps_coordinate coord1, gps_coordinate coord2) {
    // Convert coordinates to radians
    double lat1 = coord1.latitude * DEG_TO_RAD;
    double lon1 = coord1.longitude * DEG_TO_RAD;
    double lat2 = coord2.latitude * DEG_TO_RAD;
    double lon2 = coord2.longitude * DEG_TO_RAD;

    // Calculate the difference in latitude and longitude
    double dLat = lat2 - lat1;
    double dLon = lon2 - lon1;

    // Calculate the square of the half chord length
    double a = sin(dLat / 2) * sin(dLat / 2) + cos(lat1) * cos(lat2) * sin(dLon / 2) * sin(dLon / 2);

    // Calculate the great-circle distance
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    // Convert distance to kilometers
    double distance = c * EARTH_RADIUS;

    return distance;
}

// Function to simulate GPS navigation
void gps_navigation(gps_coordinate start, gps_coordinate end, double speed) {
    // Calculate the distance between the start and end coordinates
    double distance = calculate_distance(start, end);

    // Calculate the estimated travel time in hours
    double travel_time = distance / speed;

    // Simulate the journey by printing the current position and remaining distance every 10 seconds
    double elapsed_time = 0;
    while (elapsed_time < travel_time) {
        // Calculate the current position
        double progress = elapsed_time / travel_time;
        double current_lat = start.latitude + (end.latitude - start.latitude) * progress;
        double current_lon = start.longitude + (end.longitude - start.longitude) * progress;
        gps_coordinate current_coord = {current_lat, current_lon};

        // Calculate the remaining distance
        double remaining_distance = calculate_distance(current_coord, end);

        // Print the current position and remaining distance
        printf("Current position: (%f, %f)\n", current_lat, current_lon);
        printf("Remaining distance: %f km\n", remaining_distance);

        // Wait for 10 seconds
        sleep(10);

        // Increment the elapsed time
        elapsed_time += 10.0;
    }

    // Print the arrival message
    printf("Arrived at destination!\n");
}

int main() {
    // Define the start and end coordinates
    gps_coordinate start = {37.7749, -122.4194}; // San Francisco, CA
    gps_coordinate end = {34.0522, -118.2437}; // Los Angeles, CA

    // Define the speed in kilometers per hour
    double speed = 100.0;

    // Simulate GPS navigation
    gps_navigation(start, end, speed);

    return 0;
}