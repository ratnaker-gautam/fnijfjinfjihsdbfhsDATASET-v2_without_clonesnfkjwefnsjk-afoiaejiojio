//Gemma-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: enthusiastic
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#define PI 3.14159

// Define a structure to represent a GPS satellite
typedef struct Satellite {
    double x;
    double y;
    double z;
    double azimuth;
    double elevation;
} Satellite;

// Define a function to calculate the distance to a satellite
double calculateDistance(double x, double y, double z) {
    return sqrt(x * x + y * y + z * z);
}

// Define a function to calculate the angle of elevation
double calculateElevation(double x, double y, double z) {
    return atan2(z, sqrt(x * x + y * y)) * 180 / PI;
}

// Define a function to calculate the azimuth
double calculateAzimuth(double x, double y) {
    return atan2(y, x) * 180 / PI;
}

int main() {
    // Create an array of GPS satellites
    Satellite satellites[] = {
        {1023.5, 2000.0, 1000.0, 60.0, 45.0},
        {1023.5, 2000.0, 1000.0, 120.0, 30.0},
        {1023.5, 2000.0, 1000.0, 180.0, 15.0},
        {1023.5, 2000.0, 1000.0, 240.0, 0.0}
    };

    // Get the user's current position
    double x = 1000.0;
    double y = 2000.0;
    double z = 1000.0;

    // Calculate the distance to each satellite
    double distances[] = {
        calculateDistance(x - satellites[0].x, y - satellites[0].y, z - satellites[0].z),
        calculateDistance(x - satellites[1].x, y - satellites[1].y, z - satellites[1].z),
        calculateDistance(x - satellites[2].x, y - satellites[2].y, z - satellites[2].z),
        calculateDistance(x - satellites[3].x, y - satellites[3].y, z - satellites[3].z)
    };

    // Calculate the angle of elevation for each satellite
    double elevations[] = {
        calculateElevation(x - satellites[0].x, y - satellites[0].y, z - satellites[0].z),
        calculateElevation(x - satellites[1].x, y - satellites[1].y, z - satellites[1].z),
        calculateElevation(x - satellites[2].x, y - satellites[2].y, z - satellites[2].z),
        calculateElevation(x - satellites[3].x, y - satellites[3].y, z - satellites[3].z)
    };

    // Calculate the azimuth for each satellite
    double azimuths[] = {
        calculateAzimuth(x - satellites[0].x, y - satellites[0].y),
        calculateAzimuth(x - satellites[1].x, y - satellites[1].y),
        calculateAzimuth(x - satellites[2].x, y - satellites[2].y),
        calculateAzimuth(x - satellites[3].x, y - satellites[3].y)
    };

    // Display the results
    for (int i = 0; i < 4; i++) {
        printf("Satellite %d:\n", i + 1);
        printf("Distance: %.2f meters\n", distances[i]);
        printf("Elevation: %.2f degrees\n", elevations[i]);
        printf("Azimuth: %.2f degrees\n", azimuths[i]);
        printf("\n");
    }

    return 0;
}