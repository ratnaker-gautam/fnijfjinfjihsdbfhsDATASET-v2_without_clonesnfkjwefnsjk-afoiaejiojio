//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// GPS coordinates
#define LAT_MAX 90
#define LAT_MIN -90
#define LNG_MAX 180
#define LNG_MIN -180

typedef struct {
    double lat;
    double lng;
} gps_coord;

gps_coord current_location;
gps_coord destination;

void set_location(double lat, double lng) {
    current_location.lat = lat;
    current_location.lng = lng;
}

void set_destination(double lat, double lng) {
    destination.lat = lat;
    destination.lng = lng;
}

double distance(double lat1, double lng1, double lat2, double lng2) {
    double dlat = lat2 - lat1;
    double dlon = lng2 - lng1;
    double a = sin(dlat/2) * sin(dlat/2) + cos(lat1) * cos(lat2) * sin(dlon/2) * sin(dlon/2);
    double c = 2 * atan2(sqrt(a), sqrt(1-a));
    double distance = 6371 * c; // Earth's radius in kilometers
    return distance;
}

void get_direction(double lat1, double lng1, double lat2, double lng2) {
    double dlat = lat2 - lat1;
    double dlon = lng2 - lng1;
    double y = sin(dlat) * cos(lng2);
    double x = cos(lat1) * sin(lng2) - sin(lat1) * cos(lng2) * cos(dlat);
    double theta = atan2(y, x);
    if (theta < 0) {
        theta += 2 * PI;
    }
    printf("Direction: %f degrees\n", theta * 180 / PI);
}

void navigate() {
    double distance_remaining;
    double current_lat, current_lng, dest_lat, dest_lng;
    set_location(current_location.lat, current_location.lng);
    set_destination(destination.lat, destination.lng);
    while (1) {
        current_lat = current_location.lat;
        current_lng = current_location.lng;
        dest_lat = destination.lat;
        dest_lng = destination.lng;
        distance_remaining = distance(current_lat, current_lng, dest_lat, dest_lng);
        printf("Current location: (%f, %f)\n", current_lat, current_lng);
        printf("Destination: (%f, %f)\n", dest_lat, dest_lng);
        printf("Distance remaining: %.2f km\n", distance_remaining);
        get_direction(current_lat, current_lng, dest_lat, dest_lng);
        if (distance_remaining < 0.1) {
            printf("You have reached your destination!\n");
            break;
        }
    }
}

int main() {
    set_location(37.7749, -122.4194); // San Francisco
    set_destination(40.7128, -74.0060); // New York
    navigate();
    return 0;
}