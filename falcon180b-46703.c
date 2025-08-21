//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846
#define EARTH_RADIUS 6371.0

typedef struct {
    double latitude;
    double longitude;
} GPS_Coordinates;

GPS_Coordinates current_location;
GPS_Coordinates destination;
double distance;
double bearing;

void initialize_gps() {
    current_location.latitude = 37.7749;
    current_location.longitude = -122.4194;
    destination.latitude = 40.7128;
    destination.longitude = -74.0060;
    distance = 0.0;
    bearing = 0.0;
}

void calculate_distance() {
    double dlat = destination.latitude - current_location.latitude;
    double dlon = destination.longitude - current_location.longitude;
    double a = sin(dlat/2) * sin(dlat/2) + cos(current_location.latitude) * cos(destination.latitude) * sin(dlon/2) * sin(dlon/2);
    double c = 2 * atan2(sqrt(a), sqrt(1-a));
    distance = EARTH_RADIUS * c;
}

void calculate_bearing() {
    double dlon = destination.longitude - current_location.longitude;
    double y = sin(dlon) * cos(destination.latitude);
    double x = cos(current_location.latitude) * sin(destination.latitude) - sin(current_location.latitude) * cos(destination.latitude) * cos(dlon);
    bearing = atan2(y, x);
}

void print_gps_data() {
    printf("Current location: %.4f, %.4f\n", current_location.latitude, current_location.longitude);
    printf("Destination: %.4f, %.4f\n", destination.latitude, destination.longitude);
    printf("Distance: %.2f km\n", distance);
    printf("Bearing: %.2f degrees\n", bearing);
}

int main() {
    srand(time(NULL));
    initialize_gps();
    calculate_distance();
    calculate_bearing();
    print_gps_data();
    return 0;
}