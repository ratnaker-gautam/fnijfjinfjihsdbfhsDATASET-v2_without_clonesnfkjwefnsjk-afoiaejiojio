//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Constants
#define PI 3.14159
#define EARTH_RADIUS 6371.01

// Function to generate a random GPS coordinate
void generate_gps_coordinate(double *latitude, double *longitude) {
  // Generate a random latitude between -90 and 90 degrees
  *latitude = (rand() / (RAND_MAX + 1.0)) * 180.0 - 90.0;

  // Generate a random longitude between -180 and 180 degrees
  *longitude = (rand() / (RAND_MAX + 1.0)) * 360.0 - 180.0;
}

// Function to calculate the distance between two GPS coordinates
double calculate_distance(double lat1, double lon1, double lat2, double lon2) {
  // Convert the latitudes and longitudes to radians
  lat1 = lat1 * PI / 180.0;
  lon1 = lon1 * PI / 180.0;
  lat2 = lat2 * PI / 180.0;
  lon2 = lon2 * PI / 180.0;

  // Calculate the difference between the latitudes and longitudes
  double dLat = lat2 - lat1;
  double dLon = lon2 - lon1;

  // Calculate the square of the distance
  double a = pow(sin(dLat / 2.0), 2) + cos(lat1) * cos(lat2) * pow(sin(dLon / 2.0), 2);

  // Calculate the distance
  double distance = 2 * EARTH_RADIUS * atan2(sqrt(a), sqrt(1 - a));

  return distance;
}

// Function to simulate a GPS navigation system
void gps_navigation() {
  // Initialize the GPS coordinates
  double latitude1, longitude1;
  generate_gps_coordinate(&latitude1, &longitude1);

  // Infinite loop to simulate the GPS navigation system
  while (1) {
    // Clear the screen
    system("clear");

    // Display the current GPS coordinates
    printf("Current GPS Coordinates:\n");
    printf("Latitude: %.6f degrees\n", latitude1);
    printf("Longitude: %.6f degrees\n", longitude1);

    // Generate a random destination GPS coordinate
    double latitude2, longitude2;
    generate_gps_coordinate(&latitude2, &longitude2);

    // Calculate the distance to the destination
    double distance = calculate_distance(latitude1, longitude1, latitude2, longitude2);

    // Display the distance to the destination
    printf("Distance to Destination: %.2f kilometers\n", distance);

    // Sleep for 1 second
    sleep(1);

    // Update the GPS coordinates
    latitude1 = latitude2;
    longitude1 = longitude2;
  }
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Simulate the GPS navigation system
  gps_navigation();

  return 0;
}