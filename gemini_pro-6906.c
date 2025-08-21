//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the GPS data structure
typedef struct {
  double latitude;
  double longitude;
  double altitude;
  double speed;
  double heading;
} GPSData;

// Generate random GPS data
GPSData generateGPSData() {
  GPSData data;
  data.latitude = 40.75 + ((double)rand() / RAND_MAX) * 0.1;
  data.longitude = -73.98 + ((double)rand() / RAND_MAX) * 0.1;
  data.altitude = 100 + ((double)rand() / RAND_MAX) * 100;
  data.speed = 50 + ((double)rand() / RAND_MAX) * 20;
  data.heading = ((double)rand() / RAND_MAX) * 360;
  return data;
}

// Simulate GPS navigation
void simulateGPSNavigation() {
  // Initialize the GPS data
  GPSData data = generateGPSData();

  // Print the initial GPS data
  printf("Initial GPS data:\n");
  printf("Latitude: %.6f\n", data.latitude);
  printf("Longitude: %.6f\n", data.longitude);
  printf("Altitude: %.2f m\n", data.altitude);
  printf("Speed: %.2f km/h\n", data.speed);
  printf("Heading: %.2f degrees\n", data.heading);

  // Simulate GPS navigation for 10 seconds
  for (int i = 0; i < 10; i++) {
    // Generate new GPS data
    data = generateGPSData();

    // Print the new GPS data
    printf("\nGPS data after %d seconds:\n", i + 1);
    printf("Latitude: %.6f\n", data.latitude);
    printf("Longitude: %.6f\n", data.longitude);
    printf("Altitude: %.2f m\n", data.altitude);
    printf("Speed: %.2f km/h\n", data.speed);
    printf("Heading: %.2f degrees\n", data.heading);

    // Sleep for 1 second
    sleep(1);
  }
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Simulate GPS navigation
  simulateGPSNavigation();

  return 0;
}