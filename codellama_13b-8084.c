//Code Llama-13B DATASET v1.0 Category: GPS Navigation Simulation ; Style: optimized
/*
 * GPS Navigation Simulation Program
 *
 * Optimized Style
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

// Global constants
#define EARTH_RADIUS 6371000 // meters
#define PI 3.14159265358979323846

// Structures
typedef struct {
    double latitude;
    double longitude;
} coordinate_t;

typedef struct {
    double distance;
    double direction;
} heading_t;

// Functions
void get_input(coordinate_t* current_location, coordinate_t* destination);
void calculate_heading(heading_t* heading, coordinate_t current_location, coordinate_t destination);
void update_location(coordinate_t* current_location, heading_t heading, double distance);

int main() {
    coordinate_t current_location;
    coordinate_t destination;
    heading_t heading;
    double distance;

    // Get input from user
    get_input(&current_location, &destination);

    // Calculate heading
    calculate_heading(&heading, current_location, destination);

    // Update current location
    update_location(&current_location, heading, distance);

    // Print output
    printf("Current Location: (%f, %f)\n", current_location.latitude, current_location.longitude);
    printf("Destination: (%f, %f)\n", destination.latitude, destination.longitude);
    printf("Heading: %f\n", heading.direction);
    printf("Distance: %f\n", heading.distance);

    return 0;
}

void get_input(coordinate_t* current_location, coordinate_t* destination) {
    printf("Enter current location (latitude, longitude): ");
    scanf("%lf %lf", &current_location->latitude, &current_location->longitude);

    printf("Enter destination (latitude, longitude): ");
    scanf("%lf %lf", &destination->latitude, &destination->longitude);
}

void calculate_heading(heading_t* heading, coordinate_t current_location, coordinate_t destination) {
    double delta_latitude = destination.latitude - current_location.latitude;
    double delta_longitude = destination.longitude - current_location.longitude;

    heading->distance = sqrt(pow(delta_latitude, 2) + pow(delta_longitude, 2));
    heading->direction = atan2(delta_longitude, delta_latitude);
}

void update_location(coordinate_t* current_location, heading_t heading, double distance) {
    current_location->latitude += distance * sin(heading.direction) / EARTH_RADIUS;
    current_location->longitude += distance * cos(heading.direction) / (EARTH_RADIUS * cos(current_location->latitude));
}