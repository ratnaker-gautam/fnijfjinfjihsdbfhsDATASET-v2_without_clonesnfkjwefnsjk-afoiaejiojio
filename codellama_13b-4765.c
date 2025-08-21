//Code Llama-13B DATASET v1.0 Category: GPS Navigation Simulation ; Style: calm
/*
 * C GPS Navigation Simulation Example Program
 *
 * This program simulates a GPS navigation system using the C programming language.
 * It uses the GPS data from the device to determine the current location and
 * calculates the distance and direction to the destination.
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define EARTH_RADIUS 6371.01

struct location {
    double latitude;
    double longitude;
};

struct gps_data {
    struct location current_location;
    struct location destination;
};

struct distance_direction {
    double distance;
    double direction;
};

/*
 * Function to calculate the distance between two locations
 */
double calculate_distance(struct location location1, struct location location2) {
    double d_lat = location2.latitude - location1.latitude;
    double d_lon = location2.longitude - location1.longitude;
    double a = sin(d_lat / 2) * sin(d_lat / 2) +
              cos(location1.latitude) * cos(location2.latitude) *
              sin(d_lon / 2) * sin(d_lon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    double distance = EARTH_RADIUS * c;
    return distance;
}

/*
 * Function to calculate the direction to the destination
 */
double calculate_direction(struct location current_location, struct location destination) {
    double direction = atan2(destination.longitude - current_location.longitude, destination.latitude - current_location.latitude);
    return direction;
}

/*
 * Function to calculate the distance and direction to the destination
 */
struct distance_direction calculate_distance_direction(struct location current_location, struct location destination) {
    struct distance_direction result;
    result.distance = calculate_distance(current_location, destination);
    result.direction = calculate_direction(current_location, destination);
    return result;
}

int main() {
    // GPS data
    struct gps_data gps;
    gps.current_location.latitude = 37.7749;
    gps.current_location.longitude = -122.4194;
    gps.destination.latitude = 37.7751;
    gps.destination.longitude = -122.4195;

    // Calculate the distance and direction to the destination
    struct distance_direction distance_direction = calculate_distance_direction(gps.current_location, gps.destination);

    // Print the result
    printf("Distance: %f\n", distance_direction.distance);
    printf("Direction: %f\n", distance_direction.direction);

    return 0;
}