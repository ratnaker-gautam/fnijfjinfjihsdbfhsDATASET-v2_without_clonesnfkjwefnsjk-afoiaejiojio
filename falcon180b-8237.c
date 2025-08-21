//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define PI 3.14159265358979323846
#define RADIUS 6371.0

// Define the GPS coordinates structure
typedef struct {
    double latitude;
    double longitude;
    double altitude;
} GPS_Coordinates;

// Define the GPS coordinates functions
GPS_Coordinates GPS_init(double lat, double lon) {
    GPS_Coordinates gps;
    gps.latitude = lat;
    gps.longitude = lon;
    gps.altitude = 0.0;
    return gps;
}

void GPS_set_altitude(GPS_Coordinates *gps, double alt) {
    gps->altitude = alt;
}

void GPS_print(GPS_Coordinates gps) {
    printf("Latitude: %.6f\n", gps.latitude);
    printf("Longitude: %.6f\n", gps.longitude);
    printf("Altitude: %.2f\n", gps.altitude);
}

// Define the GPS navigation functions
void GPS_navigate(GPS_Coordinates start, GPS_Coordinates end, double speed, double *distance, double *time) {
    // Calculate the distance between the start and end coordinates
    double d_lat = end.latitude - start.latitude;
    double d_lon = end.longitude - start.longitude;
    double a = sin(d_lat / 2) * sin(d_lat / 2) + cos(start.latitude) * cos(end.latitude) * sin(d_lon / 2) * sin(d_lon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    double d = RADIUS * c;

    // Calculate the time and distance based on the speed
    double t = d / speed;
    *distance = d;
    *time = t;
}

// Define the main function
int main() {
    // Initialize the start and end GPS coordinates
    GPS_Coordinates start = GPS_init(37.7749, -122.4194);
    GPS_Coordinates end = GPS_init(40.7128, -74.0060);

    // Set the speed in meters per second
    double speed = 20.0;

    // Calculate the distance and time between the start and end coordinates
    double distance, time;
    GPS_navigate(start, end, speed, &distance, &time);

    // Print the results
    printf("Distance: %.2f meters\n", distance);
    printf("Time: %.2f seconds\n", time);

    return 0;
}