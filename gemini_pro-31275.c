//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// GPS data structure
typedef struct {
    double lat;
    double lon;
    double alt;
    double speed;
    double heading;
} GPSData;

// Waypoint data structure
typedef struct {
    double lat;
    double lon;
} Waypoint;

// GPS simulator function
GPSData *gps_simulate(GPSData *current, double distance, double heading) {
    // Update the latitude and longitude
    current->lat += distance * cos(heading * M_PI / 180.0);
    current->lon += distance * sin(heading * M_PI / 180.0);

    // Update the altitude
    current->alt += distance * 0.01;

    // Update the speed
    current->speed = distance * 0.036;

    // Update the heading
    current->heading = heading;

    // Return the updated GPS data
    return current;
}

// Waypoint navigation function
double waypoint_navigate(GPSData *current, Waypoint *destination) {
    // Calculate the distance to the destination
    double dx = destination->lat - current->lat;
    double dy = destination->lon - current->lon;
    double distance = sqrt(dx * dx + dy * dy);

    // Calculate the heading to the destination
    double heading = atan2(dy, dx) * 180.0 / M_PI;

    // Simulate the GPS data
    current = gps_simulate(current, distance, heading);

    // Return the remaining distance to the destination
    return distance;
}

// Main function
int main() {
    // Initialize the GPS data
    GPSData current = {
        .lat = 37.775,
        .lon = -122.418,
        .alt = 0,
        .speed = 0,
        .heading = 0,
    };

    // Define the destination waypoint
    Waypoint destination = {
        .lat = 37.785,
        .lon = -122.408,
    };

    // Simulate the GPS navigation
    while (waypoint_navigate(&current, &destination) > 10) {
        // Print the GPS data
        printf("Lat: %f, Lon: %f, Alt: %f, Speed: %f, Heading: %f\n",
            current.lat, current.lon, current.alt, current.speed, current.heading);
    }

    // Print the arrival message
    printf("Arrived at the destination!\n");

    return 0;
}