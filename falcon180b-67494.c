//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the latitude and longitude of the starting point
#define START_LAT 37.774929
#define START_LON -122.419416

// Define the latitude and longitude of the destination point
#define DEST_LAT 40.712776
#define DEST_LON -74.005974

// Define the Earth's radius in miles
#define EARTH_RADIUS 3958.75

int main() {

    // Initialize variables
    double lat1, lon1, lat2, lon2, dLat, dLon, a, c, distance;
    char dir;

    // Get the current latitude and longitude
    lat1 = START_LAT;
    lon1 = START_LON;

    // Get the destination latitude and longitude
    lat2 = DEST_LAT;
    lon2 = DEST_LON;

    // Calculate the differences in latitude and longitude
    dLat = lat2 - lat1;
    dLon = lon2 - lon1;

    // Calculate the great-circle distance
    a = sin(dLat / 2) * sin(dLat / 2) + cos(lat1) * cos(lat2) * sin(dLon / 2) * sin(dLon / 2);
    c = 2 * atan2(sqrt(a), sqrt(1 - a));
    distance = EARTH_RADIUS * c;

    // Calculate the direction of travel
    if (lon2 > lon1) {
        dir = 'E';
    } else if (lon2 < lon1) {
        dir = 'W';
    }

    // Print the results
    printf("Distance from %s to %s: %.2f miles\n", "San Francisco", "New York City", distance);
    printf("Direction of travel: %c\n", dir);

    return 0;
}