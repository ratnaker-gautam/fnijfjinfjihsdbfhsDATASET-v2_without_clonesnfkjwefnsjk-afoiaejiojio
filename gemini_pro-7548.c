//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <time.h>

// Define the structure of a GPS coordinate.
typedef struct {
    double latitude;
    double longitude;
    double altitude;
} gps_coordinate;

// Define the structure of a GPS device.
typedef struct {
    gps_coordinate current_position;
    double speed;
    double heading;
} gps_device;

// Define the function to initialize a GPS device.
void gps_init(gps_device *gps, double latitude, double longitude, double altitude, double speed, double heading) {
    gps->current_position.latitude = latitude;
    gps->current_position.longitude = longitude;
    gps->current_position.altitude = altitude;
    gps->speed = speed;
    gps->heading = heading;
}

// Define the function to update the position of a GPS device.
void gps_update(gps_device *gps, double dt) {
    // Calculate the distance traveled in the given time interval.
    double distance = gps->speed * dt;

    // Calculate the change in latitude and longitude.
    double dlat = distance * cos(gps->heading * M_PI / 180.0);
    double dlon = distance * sin(gps->heading * M_PI / 180.0) / cos(gps->current_position.latitude * M_PI / 180.0);

    // Update the current position.
    gps->current_position.latitude += dlat;
    gps->current_position.longitude += dlon;
}

// Define the function to simulate the movement of a GPS device.
void gps_simulate(gps_device *gps, double duration) {
    // Initialize the time step.
    double dt = 1.0;

    // Simulate the movement of the GPS device for the given duration.
    for (double t = 0.0; t < duration; t += dt) {
        // Update the position of the GPS device.
        gps_update(gps, dt);

        // Print the current position of the GPS device.
        printf("Latitude: %f, Longitude: %f, Altitude: %f\n", gps->current_position.latitude, gps->current_position.longitude, gps->current_position.altitude);
    }
}

// Define the main function.
int main() {
    // Initialize a GPS device.
    gps_device gps;
    gps_init(&gps, 37.7749, -122.4194, 0.0, 10.0, 90.0);

    // Simulate the movement of the GPS device for 10 seconds.
    gps_simulate(&gps, 10.0);

    return 0;
}