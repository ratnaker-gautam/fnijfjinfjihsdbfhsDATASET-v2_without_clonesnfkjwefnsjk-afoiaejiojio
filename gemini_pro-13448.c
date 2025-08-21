//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Define the structure of a GPS coordinate
typedef struct {
    double latitude;
    double longitude;
    double altitude;
} GPS_Coordinate;

// Define the structure of a GPS device
typedef struct {
    GPS_Coordinate current_position;
    double speed;
    double heading;
} GPS_Device;

// Define the function to initialize a GPS device
void initialize_gps_device(GPS_Device *gps_device) {
    // Set the initial position of the GPS device
    gps_device->current_position.latitude = 0.0;
    gps_device->current_position.longitude = 0.0;
    gps_device->current_position.altitude = 0.0;

    // Set the initial speed of the GPS device
    gps_device->speed = 0.0;

    // Set the initial heading of the GPS device
    gps_device->heading = 0.0;
}

// Define the function to update the position of a GPS device
void update_gps_device(GPS_Device *gps_device, double dt) {
    // Update the latitude of the GPS device
    gps_device->current_position.latitude += dt * gps_device->speed * cos(gps_device->heading);

    // Update the longitude of the GPS device
    gps_device->current_position.longitude += dt * gps_device->speed * sin(gps_device->heading);

    // Update the altitude of the GPS device
    gps_device->current_position.altitude += dt * gps_device->speed * tan(gps_device->heading);
}

// Define the function to print the position of a GPS device
void print_gps_device(GPS_Device *gps_device) {
    // Print the latitude of the GPS device
    printf("Latitude: %f\n", gps_device->current_position.latitude);

    // Print the longitude of the GPS device
    printf("Longitude: %f\n", gps_device->current_position.longitude);

    // Print the altitude of the GPS device
    printf("Altitude: %f\n", gps_device->current_position.altitude);
}

// Define the main function
int main() {
    // Initialize a GPS device
    GPS_Device gps_device;
    initialize_gps_device(&gps_device);

    // Set the speed of the GPS device
    gps_device.speed = 10.0;

    // Set the heading of the GPS device
    gps_device.heading = M_PI / 4;

    // Update the position of the GPS device for 10 seconds
    for (double t = 0.0; t < 10.0; t += 0.1) {
        update_gps_device(&gps_device, 0.1);
    }

    // Print the position of the GPS device
    print_gps_device(&gps_device);

    return 0;
}