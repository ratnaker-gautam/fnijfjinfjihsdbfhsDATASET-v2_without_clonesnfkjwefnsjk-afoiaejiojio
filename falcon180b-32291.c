//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159265358979323846
#define RADIUS 6371.01 // Earth's radius in km

// Function to calculate the distance between two GPS coordinates
double distance(double lat1, double lon1, double lat2, double lon2) {
    double dLat = lat2 - lat1;
    double dLon = lon2 - lon1;
    double a = sin(dLat / 2) * sin(dLat / 2) + cos(lat1) * cos(lat2) * sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return RADIUS * c;
}

// Function to convert GPS coordinates from degrees to radians
void deg2rad(double *deg, double *rad) {
    *rad = (*deg) * (PI / 180);
}

// Function to generate a random GPS coordinate within a given range
void generateRandomCoordinate(double centerLat, double centerLon, double range, double *lat, double *lon) {
    double latRange = range * (2 * PI / 360);
    double lonRange = range * (2 * PI / 360);

    *lat = centerLat + (rand() % 1000000) / 1000000 * latRange;
    *lon = centerLon + (rand() % 1000000) / 1000000 * lonRange;
}

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Define GPS coordinates of two locations
    double location1Lat, location1Lon, location2Lat, location2Lon;
    location1Lat = 37.774929;
    location1Lon = -122.419416;
    location2Lat = 40.712776;
    location2Lon = -74.005974;

    // Convert GPS coordinates to radians
    double lat1, lon1, lat2, lon2;
    deg2rad(&location1Lat, &lat1);
    deg2rad(&location1Lon, &lon1);
    deg2rad(&location2Lat, &lat2);
    deg2rad(&location2Lon, &lon2);

    // Generate random coordinates within a 50 km range of the two locations
    double randomLat1, randomLon1, randomLat2, randomLon2;
    generateRandomCoordinate(lat1, lon1, 50, &randomLat1, &randomLon1);
    generateRandomCoordinate(lat2, lon2, 50, &randomLat2, &randomLon2);

    // Calculate the distance between the two random coordinates
    double distance1 = distance(lat1, lon1, randomLat1, randomLon1);
    double distance2 = distance(lat2, lon2, randomLat2, randomLon2);

    // Print the results
    printf("Distance between Location 1 and random coordinate: %.2f km\n", distance1);
    printf("Distance between Location 2 and random coordinate: %.2f km\n", distance2);

    return 0;
}