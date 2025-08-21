//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Define the GPS data structure
typedef struct {
  double latitude;
  double longitude;
  double altitude;
  double speed;
  double heading;
  time_t timestamp;
} GPSData;

// Generate a random GPS data point
GPSData generateRandomGPSData() {
  GPSData data;
  data.latitude = (double)rand() / (double)RAND_MAX * 180 - 90;
  data.longitude = (double)rand() / (double)RAND_MAX * 360 - 180;
  data.altitude = (double)rand() / (double)RAND_MAX * 10000;
  data.speed = (double)rand() / (double)RAND_MAX * 100;
  data.heading = (double)rand() / (double)RAND_MAX * 360;
  data.timestamp = time(NULL);
  return data;
}

// Print the GPS data point
void printGPSData(GPSData data) {
  printf("Latitude: %.6f\n", data.latitude);
  printf("Longitude: %.6f\n", data.longitude);
  printf("Altitude: %.2f m\n", data.altitude);
  printf("Speed: %.2f km/h\n", data.speed);
  printf("Heading: %.2f degrees\n", data.heading);
  printf("Timestamp: %s\n", ctime(&data.timestamp));
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a random GPS data point
  GPSData data = generateRandomGPSData();

  // Print the GPS data point
  printGPSData(data);

  return 0;
}