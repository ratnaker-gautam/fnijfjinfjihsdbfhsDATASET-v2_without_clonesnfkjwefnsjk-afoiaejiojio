//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: genious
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

// Generate a random GPS data point
GPSData generateGPSData() {
  GPSData data;

  // Set the latitude and longitude to a random value between -90 and 90 degrees
  data.latitude = -90.0 + (90.0 - -90.0) * ((double)rand() / (double)RAND_MAX);
  data.longitude = -180.0 + (180.0 - -180.0) * ((double)rand() / (double)RAND_MAX);

  // Set the altitude to a random value between 0 and 1000 meters
  data.altitude = 0.0 + (1000.0 - 0.0) * ((double)rand() / (double)RAND_MAX);

  // Set the speed to a random value between 0 and 100 kilometers per hour
  data.speed = 0.0 + (100.0 - 0.0) * ((double)rand() / (double)RAND_MAX);

  // Set the heading to a random value between 0 and 360 degrees
  data.heading = 0.0 + (360.0 - 0.0) * ((double)rand() / (double)RAND_MAX);

  return data;
}

// Print the GPS data to the console
void printGPSData(GPSData data) {
  printf("Latitude: %f\n", data.latitude);
  printf("Longitude: %f\n", data.longitude);
  printf("Altitude: %f\n", data.altitude);
  printf("Speed: %f\n", data.speed);
  printf("Heading: %f\n", data.heading);
}

// Simulate the GPS navigation
void simulateGPSNavigation() {
  // Generate a random GPS data point
  GPSData data = generateGPSData();

  // Print the GPS data to the console
  printGPSData(data);

  // Simulate the movement of the GPS device
  while (1) {
    // Generate a new random GPS data point
    data = generateGPSData();

    // Print the new GPS data to the console
    printGPSData(data);

    // Sleep for 1 second
    sleep(1);
  }
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Simulate the GPS navigation
  simulateGPSNavigation();

  return 0;
}