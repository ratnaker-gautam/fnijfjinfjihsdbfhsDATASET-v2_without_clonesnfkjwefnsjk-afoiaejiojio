//Code Llama-13B DATASET v1.0 Category: GPS Navigation Simulation ; Style: standalone
/*
 * C GPS Navigation Simulation
 *
 * This program simulates a GPS navigation system that calculates the distance
 * and direction to a destination based on the current location and the
 * destination's latitude and longitude coordinates.
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Structure to hold the coordinates of a location
typedef struct {
    double latitude;
    double longitude;
} Coordinates;

// Function to calculate the distance between two coordinates
double calculateDistance(Coordinates current, Coordinates destination) {
    // Calculate the distance between the two coordinates
    double distance = sqrt(pow((destination.latitude - current.latitude), 2) + pow((destination.longitude - current.longitude), 2));

    // Return the distance
    return distance;
}

// Function to calculate the direction to a destination
double calculateDirection(Coordinates current, Coordinates destination) {
    // Calculate the direction to the destination
    double direction = atan2(destination.latitude - current.latitude, destination.longitude - current.longitude);

    // Return the direction
    return direction;
}

// Function to print the distance and direction to a destination
void printDistanceAndDirection(Coordinates current, Coordinates destination) {
    // Calculate the distance and direction
    double distance = calculateDistance(current, destination);
    double direction = calculateDirection(current, destination);

    // Print the distance and direction
    printf("Distance: %f km\n", distance);
    printf("Direction: %f degrees\n", direction);
}

int main() {
    // Define the current location
    Coordinates current;
    current.latitude = 40.714353;
    current.longitude = -74.005973;

    // Define the destination
    Coordinates destination;
    destination.latitude = 34.052234;
    destination.longitude = -118.243685;

    // Print the distance and direction to the destination
    printDistanceAndDirection(current, destination);

    return 0;
}