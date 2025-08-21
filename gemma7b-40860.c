//Gemma-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: expert-level
#include <stdio.h>
#include <math.h>
#include <time.h>

#define PI 3.14159

// Define the GPS navigation simulation parameters
double lat = 43.653238;
double lng = -122.419417;
double speed = 25.0;
double heading = 32.0;
double distance = 10.0;

// Define the GPS navigation simulation functions
void calculate_distance(double lat1, double lng1, double lat2, double lng2)
{
    double dx = lng2 - lng1;
    double dy = lat2 - lat1;
    double d = sqrt(dx * dx + dy * dy) * 111.745;
    distance = d;
}

void calculate_bearing(double lat1, double lng1, double lat2, double lng2)
{
    double dx = lng2 - lng1;
    double dy = lat2 - lat1;
    double bearing = atan2(dy, dx) * 180.0 / PI;
    heading = bearing;
}

void simulate_gps_navigation()
{
    // Calculate the distance and bearing to the destination
    calculate_distance(lat, lng, lat + distance * sin(heading * PI / 180.0), lng + distance * cos(heading * PI / 180.0));
    calculate_bearing(lat, lng, lat + distance * sin(heading * PI / 180.0), lng + distance * cos(heading * PI / 180.0));

    // Print the distance and bearing
    printf("Distance: %.2f miles\n", distance);
    printf("Bearing: %.2f degrees\n", heading);
}

int main()
{
    // Simulate the GPS navigation
    simulate_gps_navigation();

    // Pause the program
    pause();

    return 0;
}