//Gemma-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159

// Define the GPS coordinates of the vehicle
double lat = 37.73323;
double lng = -122.41943;

// Define the target coordinates
double target_lat = 37.73362;
double target_lng = -122.41987;

// Define the speed of the vehicle
double speed = 50;

// Define the time interval between updates
double time_interval = 0.1;

// Define the heading of the vehicle
double heading = 0;

// Function to calculate the distance between two points
double distance(double lat1, double lng1, double lat2, double lng2)
{
    double dLat = lat2 - lat1;
    double dLng = lng2 - lng1;
    double distance = sqrt(dLat * dLat + dLng * dLng) * 111.745;
    return distance;
}

// Function to calculate the bearing between two points
double bearing(double lat1, double lng1, double lat2, double lng2)
{
    double dLat = lat2 - lat1;
    double dLng = lng2 - lng1;
    double bearing = atan2(dLng, dLat) * 180 / PI;
    return bearing;
}

// Main loop
int main()
{
    // Initialize the time
    time_t t = time(NULL);

    // Simulate the GPS navigation
    while (1)
    {
        // Calculate the distance and bearing to the target
        double distance_to_target = distance(lat, lng, target_lat, target_lng);
        double bearing_to_target = bearing(lat, lng, target_lat, target_lng);

        // Update the vehicle's position and heading
        lat += speed * time_interval * sin(heading) / 111.745;
        lng += speed * time_interval * cos(heading) / 111.745;
        heading += 1.0 * time_interval;

        // Display the current position and heading
        printf("Current position: Lat: %.6f, Lng: %.6f\n", lat, lng);
        printf("Current heading: %.2f degrees\n", heading);

        // Update the time
        t = time(NULL);
        sleep(time_interval);
    }
}