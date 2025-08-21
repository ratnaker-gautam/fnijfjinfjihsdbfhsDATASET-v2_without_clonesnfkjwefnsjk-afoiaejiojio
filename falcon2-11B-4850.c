//Falcon2-11B DATASET v1.0 Category: Simulation of the Solar System ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define EARTH_MASS 5.972e24
#define SUN_MASS 1.989e30
#define AU 1.496e11
#define DAY 24 * 60 * 60

// Function to calculate distance between two planets
double calculateDistance(double x1, double y1, double x2, double y2) {
    return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
}

// Function to calculate time between two planets
double calculateTime(double distance) {
    return (distance / AU) * DAY;
}

int main() {
    double earthX = 0;
    double earthY = 0;
    double sunX = 0;
    double sunY = 0;
    double earthVelX = 0;
    double earthVelY = 0;
    double sunVelX = 0;
    double sunVelY = 0;
    double earthVel = 0;
    double sunVel = 0;
    double earthDistance = 0;
    double sunDistance = 0;
    double earthTime = 0;
    double sunTime = 0;

    // Initialize the positions of Earth and Sun
    earthX = 0;
    earthY = 0;
    sunX = 0;
    sunY = 0;

    // Initialize the velocities of Earth and Sun
    earthVelX = 0;
    earthVelY = 0;
    sunVelX = 0;
    sunVelY = 0;

    // Initialize the velocities of Earth and Sun
    earthVel = sqrt(pow(earthVelX, 2) + pow(earthVelY, 2));
    sunVel = sqrt(pow(sunVelX, 2) + pow(sunVelY, 2));

    // Calculate the distance between Earth and Sun
    earthDistance = calculateDistance(earthX, earthY, sunX, sunY);

    // Calculate the time it takes for Earth to orbit the Sun
    earthTime = calculateTime(earthDistance);

    // Calculate the distance between Earth and Sun
    sunDistance = calculateDistance(sunX, sunY, earthX, earthY);

    // Calculate the time it takes for Sun to orbit Earth
    sunTime = calculateTime(sunDistance);

    // Print the results
    printf("Distance between Earth and Sun: %lf AU\n", earthDistance);
    printf("Time it takes for Earth to orbit the Sun: %lf days\n", earthTime);
    printf("Distance between Sun and Earth: %lf AU\n", sunDistance);
    printf("Time it takes for Sun to orbit Earth: %lf days\n", sunTime);

    return 0;
}