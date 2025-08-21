//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Romeo and Juliet GPS Navigation Simulation

// Define the two lovers' coordinates
double romeo_lat = 45.5140;
double romeo_lon = -122.6799;
double juliet_lat = 45.5133;
double juliet_lon = -122.6805;

// Define the distance threshold for "close enough"
double distance_threshold = 0.001; // In kilometers

// Define the maximum number of iterations
int max_iterations = 1000;

// Main function
int main() {
    // Initialize the current coordinates of Romeo and Juliet
    double romeo_current_lat = romeo_lat;
    double romeo_current_lon = romeo_lon;
    double juliet_current_lat = juliet_lat;
    double juliet_current_lon = juliet_lon;

    // Initialize the iteration counter
    int iteration = 0;

    // Loop until Romeo and Juliet are close enough or the maximum number of iterations is reached
    while (iteration < max_iterations) {
        // Calculate the distance between Romeo and Juliet
        double distance = sqrt(pow(romeo_current_lat - juliet_current_lat, 2) + pow(romeo_current_lon - juliet_current_lon, 2));

        // If Romeo and Juliet are close enough, print a message and break out of the loop
        if (distance < distance_threshold) {
            printf("Romeo and Juliet have found each other!\n");
            break;
        }

        // Otherwise, update the current coordinates of Romeo and Juliet
        romeo_current_lat += 0.0001;
        romeo_current_lon += 0.0001;
        juliet_current_lat -= 0.0001;
        juliet_current_lon -= 0.0001;

        // Increment the iteration counter
        iteration++;
    }

    // If the maximum number of iterations was reached without Romeo and Juliet finding each other, print a message
    if (iteration == max_iterations) {
        printf("Romeo and Juliet could not find each other.\n");
    }

    return 0;
}