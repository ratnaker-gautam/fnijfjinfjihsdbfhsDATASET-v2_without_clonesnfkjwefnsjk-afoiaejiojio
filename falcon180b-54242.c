//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846

// Define the Earth's radius in meters
#define EARTH_RADIUS 6371000

// Define the latitude and longitude of the starting point
#define START_LAT 37.7749
#define START_LON -122.4194

// Define the latitude and longitude of the destination
#define DEST_LAT 40.7128
#define DEST_LON -74.0060

// Define the number of data points to simulate
#define NUM_POINTS 100

// Define the time interval between data points in seconds
#define TIME_INTERVAL 10

int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Simulate GPS data
    for (int i = 0; i < NUM_POINTS; i++) {
        // Generate random latitude and longitude values
        double lat = START_LAT + (DEST_LAT - START_LAT) * i / (NUM_POINTS - 1);
        double lon = START_LON + (DEST_LON - START_LON) * i / (NUM_POINTS - 1);

        // Calculate the distance between the current point and the starting point
        double dist = 2 * EARTH_RADIUS * atan2(sqrt(pow(sin((lat - START_LAT) * PI / 180), 2) + cos(START_LAT * PI / 180) * cos(lat * PI / 180) * pow(sin((lon - START_LON) * PI / 180), 2)), sqrt(pow(sin((lat - START_LAT) * PI / 180), 2) + cos(START_LAT * PI / 180) * cos(lat * PI / 180) * cos((lon - START_LON) * PI / 180)));

        // Calculate the bearing (direction) from the starting point to the current point
        double bearing = atan2(sin((lon - START_LON) * PI / 180), cos(START_LAT * PI / 180) * sin(lat * PI / 180) - sin(START_LAT * PI / 180) * cos(lat * PI / 180) * cos((lon - START_LON) * PI / 180)) * 180 / PI;

        // Calculate the speed based on the distance traveled since the last data point
        double speed = dist / TIME_INTERVAL;

        // Print the current data point
        printf("%.6f,%.6f,%.2f,%.2f\n", lat, lon, bearing, speed);

        // Wait for the specified time interval
        sleep(TIME_INTERVAL);
    }

    return 0;
}