//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Define the GPS data structure
typedef struct {
  double latitude;
  double longitude;
  double altitude;
  double speed;
  double heading;
} GPSData;

// Define the simulation configuration structure
typedef struct {
  double latitudeMin;
  double latitudeMax;
  double longitudeMin;
  double longitudeMax;
  double altitudeMin;
  double altitudeMax;
  double speedMin;
  double speedMax;
  double headingMin;
  double headingMax;
  int numSamples;
} SimulationConfig;

// Generate a random GPS data point within the specified configuration
GPSData generateGPSData(SimulationConfig config) {
  GPSData data;
  data.latitude = config.latitudeMin + (config.latitudeMax - config.latitudeMin) * (double)rand() / (double)RAND_MAX;
  data.longitude = config.longitudeMin + (config.longitudeMax - config.longitudeMin) * (double)rand() / (double)RAND_MAX;
  data.altitude = config.altitudeMin + (config.altitudeMax - config.altitudeMin) * (double)rand() / (double)RAND_MAX;
  data.speed = config.speedMin + (config.speedMax - config.speedMin) * (double)rand() / (double)RAND_MAX;
  data.heading = config.headingMin + (config.headingMax - config.headingMin) * (double)rand() / (double)RAND_MAX;
  return data;
}

// Simulate GPS data and print it to the console
void simulateGPS(SimulationConfig config) {
  // Initialize the random number generator
  srand(time(NULL));

  // Generate the GPS data
  for (int i = 0; i < config.numSamples; i++) {
    GPSData data = generateGPSData(config);
    printf("%f, %f, %f, %f, %f\n", data.latitude, data.longitude, data.altitude, data.speed, data.heading);
  }
}

int main() {
  // Define the simulation configuration
  SimulationConfig config;
  config.latitudeMin = -90.0;
  config.latitudeMax = 90.0;
  config.longitudeMin = -180.0;
  config.longitudeMax = 180.0;
  config.altitudeMin = 0.0;
  config.altitudeMax = 10000.0;
  config.speedMin = 0.0;
  config.speedMax = 100.0;
  config.headingMin = 0.0;
  config.headingMax = 360.0;
  config.numSamples = 100;

  // Simulate the GPS data
  simulateGPS(config);

  return 0;
}