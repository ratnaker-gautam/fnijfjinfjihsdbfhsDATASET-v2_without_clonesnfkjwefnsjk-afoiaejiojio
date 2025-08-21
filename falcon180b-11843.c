//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846
#define EARTH_RADIUS 6371.01

// GPS coordinates structure
typedef struct {
    double latitude;
    double longitude;
} gps_coords_t;

// GPS location structure
typedef struct {
    gps_coords_t current_location;
    gps_coords_t destination;
    double distance_to_destination;
} gps_location_t;

// Function to calculate the distance between two GPS coordinates
double calculate_distance(double lat1, double lon1, double lat2, double lon2) {
    double dlat = lat2 - lat1;
    double dlon = lon2 - lon1;

    double a = sin(dlat / 2) * sin(dlat / 2) + cos(lat1) * cos(lat2) * sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    double distance = EARTH_RADIUS * c;

    return distance;
}

// Function to generate a random GPS coordinate
gps_coords_t generate_random_coordinate() {
    gps_coords_t coords;
    coords.latitude = rand() % 180 - 90;
    coords.longitude = rand() % 360 - 180;

    return coords;
}

// Function to generate a random GPS location
gps_location_t generate_random_location() {
    gps_location_t location;
    location.current_location = generate_random_coordinate();
    location.destination = generate_random_coordinate();
    location.distance_to_destination = calculate_distance(location.current_location.latitude, location.current_location.longitude, location.destination.latitude, location.destination.longitude);

    return location;
}

// Function to print a GPS coordinate
void print_coordinate(gps_coords_t coords) {
    printf("Latitude: %.2f\n", coords.latitude);
    printf("Longitude: %.2f\n", coords.longitude);
}

// Function to print a GPS location
void print_location(gps_location_t location) {
    printf("Current location: ");
    print_coordinate(location.current_location);
    printf("Destination: ");
    print_coordinate(location.destination);
    printf("Distance to destination: %.2f km\n", location.distance_to_destination);
}

// Main function
int main() {
    srand(time(NULL));

    gps_location_t location = generate_random_location();
    print_location(location);

    return 0;
}