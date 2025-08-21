//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Define the maximum number of waypoints
#define MAX_WAYPOINTS 100

// Define the structure of a waypoint
typedef struct waypoint {
    double latitude;
    double longitude;
} waypoint;

// Define the structure of a GPS receiver
typedef struct gps_receiver {
    waypoint current_position;
    waypoint destination;
    double speed;
    double heading;
} gps_receiver;

// Initialize the GPS receiver
void gps_init(gps_receiver *gps, waypoint destination) {
    // Set the current position to the starting point
    gps->current_position.latitude = 0.0;
    gps->current_position.longitude = 0.0;

    // Set the destination
    gps->destination = destination;

    // Set the speed to 0 km/h
    gps->speed = 0.0;

    // Set the heading to 0 degrees
    gps->heading = 0.0;
}

// Update the GPS receiver
void gps_update(gps_receiver *gps) {
    // Update the current position
    gps->current_position.latitude += gps->speed * cos(gps->heading) * 0.001;
    gps->current_position.longitude += gps->speed * sin(gps->heading) * 0.001;

    // Update the speed
    gps->speed += 0.1;

    // Update the heading
    gps->heading += 0.01;
}

// Check if the GPS receiver has reached the destination
int gps_is_at_destination(gps_receiver *gps) {
    return (gps->current_position.latitude == gps->destination.latitude && gps->current_position.longitude == gps->destination.longitude);
}

// Print the GPS receiver's current position
void gps_print_position(gps_receiver *gps) {
    printf("Current position: (%f, %f)\n", gps->current_position.latitude, gps->current_position.longitude);
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create a GPS receiver
    gps_receiver gps;

    // Set the destination
    waypoint destination;
    destination.latitude = 51.5074;
    destination.longitude = -0.1278;

    // Initialize the GPS receiver
    gps_init(&gps, destination);

    // Update the GPS receiver until it reaches the destination
    while (!gps_is_at_destination(&gps)) {
        gps_update(&gps);
        gps_print_position(&gps);
    }

    // Print the final position
    printf("Final position: (%f, %f)\n", gps.current_position.latitude, gps.current_position.longitude);

    return 0;
}