//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the latitude and longitude of the starting point
#define START_LAT 37.774929
#define START_LON -122.419416

// Define the latitude and longitude of the destination
#define DEST_LAT 40.712776
#define DEST_LON -74.005974

// Define the radius of the Earth in kilometers
#define EARTH_RADIUS 6371.01

int main()
{
    // Calculate the distance between the starting point and destination
    double lat1 = START_LAT * M_PI / 180;
    double lon1 = START_LON * M_PI / 180;
    double lat2 = DEST_LAT * M_PI / 180;
    double lon2 = DEST_LON * M_PI / 180;

    double dlat = lat2 - lat1;
    double dlon = lon2 - lon1;

    double a = pow(sin(dlat / 2), 2) + cos(lat1) * cos(lat2) * pow(sin(dlon / 2), 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    double distance = EARTH_RADIUS * c;

    // Calculate the bearing (direction) from the starting point to the destination
    double y = sin(dlon) * cos(lat2);
    double x = cos(lat1) * sin(lat2) - sin(lat1) * cos(lat2) * cos(dlon);
    double bearing = atan2(y, x);

    // Convert the bearing from radians to degrees
    bearing = bearing * 180 / M_PI;

    // Calculate the time it takes to travel the distance at a given speed
    double speed = 80; // in km/h
    double time = distance / speed;

    // Convert the time from hours to minutes
    time = time * 60;

    // Print the results
    printf("Distance: %.2f km\n", distance);
    printf("Bearing: %.2f degrees\n", bearing);
    printf("Travel time: %.2f minutes\n", time);

    return 0;
}