//Falcon2-11B DATASET v1.0 Category: GPS Navigation Simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>

int main() {
    srand(time(0));
    struct timeval start, end;
    gettimeofday(&start, NULL);

    // Initialize GPS coordinates
    double lat1, lon1, lat2, lon2;
    lat1 = 37.7749;
    lon1 = -122.4194;
    lat2 = 37.7749;
    lon2 = -122.4194;

    // Generate random latitude and longitude within a certain range
    double lat_range = 0.5;
    double lon_range = 0.5;
    double lat_diff, lon_diff;
    lat_diff = (rand() % 100) * lat_range;
    lon_diff = (rand() % 100) * lon_range;
    lat1 += lat_diff;
    lon1 += lon_diff;
    lat_diff = (rand() % 100) * lat_range;
    lon_diff = (rand() % 100) * lon_range;
    lat2 += lat_diff;
    lon2 += lon_diff;

    // Calculate distance between two points
    double distance = sqrt(pow(lat1 - lat2, 2) + pow(lon1 - lon2, 2));

    // Calculate route
    if (distance <= 1) {
        printf("You are already at the destination!\n");
    } else {
        double angle = atan2(lat2 - lat1, lon2 - lon1);
        double bearing = atan2(fabs(sin(angle)), cos(angle));
        double bearing_diff = (bearing - (rand() % 360)) * 2;
        if (bearing_diff < 0) {
            bearing_diff += 360;
        }
        double bearing_offset = M_PI / 180 * bearing_diff;
        lat1 = atan(sinh(lat1) * cosh(lat2) - cosh(lat1) * sinh(lat2) * cos(bearing_offset));
        lon1 = asin(sin(lon1) * cos(bearing_offset) + cos(lon1) * sin(lat2) * cos(lat1));
        lat_diff = (rand() % 100) * lat_range;
        lon_diff = (rand() % 100) * lon_range;
        lat1 += lat_diff;
        lon1 += lon_diff;
    }

    // Calculate route time
    double route_time = distance / 100;
    printf("Your GPS Navigation Simulation:\n");
    printf("Current location: %.2f, %.2f\n", lat1, lon1);
    printf("Destination: %.2f, %.2f\n", lat2, lon2);
    printf("Route distance: %.2f km\n", distance);
    printf("Route time: %.2f minutes\n", route_time);

    // Get end time and calculate total time
    gettimeofday(&end, NULL);
    double total_time = (end.tv_sec - start.tv_sec) + (end.tv_usec - start.tv_usec) / 1000000.0;
    printf("Total simulation time: %.2f seconds\n", total_time);

    return 0;
}