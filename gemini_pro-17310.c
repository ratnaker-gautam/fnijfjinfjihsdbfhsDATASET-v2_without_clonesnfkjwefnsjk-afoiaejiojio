//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define EARTH_RADIUS 6378.137
#define LATITUDE_DEGREES 90
#define LONGITUDE_DEGREES 180
#define MAX_ALTITUDE 10000

typedef struct {
    double latitude;
    double longitude;
    double altitude;
} Location;

Location gps_init(void) {
    Location location;
    location.latitude = 0;
    location.longitude = 0;
    location.altitude = 0;
    return location;
}

void gps_update(Location *location, double latitude, double longitude, double altitude) {
    if (latitude >= -LATITUDE_DEGREES && latitude <= LATITUDE_DEGREES) {
        location->latitude = latitude;
    }
    if (longitude >= -LONGITUDE_DEGREES && longitude <= LONGITUDE_DEGREES) {
        location->longitude = longitude;
    }
    if (altitude >= 0 && altitude <= MAX_ALTITUDE) {
        location->altitude = altitude;
    }
}

void gps_print(Location location) {
    printf("Latitude: %.6f degrees\n", location.latitude);
    printf("Longitude: %.6f degrees\n", location.longitude);
    printf("Altitude: %.2f meters\n", location.altitude);
}

int main(void) {
    Location location = gps_init();

    // Simulate GPS data
    double latitude = 0;
    double longitude = 0;
    double altitude = 0;

    while (1) {
        // Update GPS data
        gps_update(&location, latitude, longitude, altitude);

        // Print GPS data
        gps_print(location);

        // What?! I'm on the moon?
        if (location.altitude > 384400) {
            printf("Houston, we have a problem!\n");
            break;
        }

        // Generate random values for next GPS update
        latitude += (double)rand() / (double)RAND_MAX * 2 * LATITUDE_DEGREES - LATITUDE_DEGREES;
        longitude += (double)rand() / (double)RAND_MAX * 2 * LONGITUDE_DEGREES - LONGITUDE_DEGREES;
        altitude += (double)rand() / (double)RAND_MAX * 2 * MAX_ALTITUDE - MAX_ALTITUDE;

        // Sleep for a while
        sleep(1);
    }

    return 0;
}