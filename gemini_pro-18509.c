//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the GPS data structure
typedef struct {
  double latitude;
  double longitude;
  double altitude;
  double speed;
  double heading;
} GPSData;

// Define the navigation simulation function
void navigate(GPSData *gpsData, char *destination) {
  // Get the current time
  time_t currentTime = time(NULL);

  // Set the initial GPS data
  gpsData->latitude = 37.386051;
  gpsData->longitude = -122.083855;
  gpsData->altitude = 0;
  gpsData->speed = 0;
  gpsData->heading = 0;

  // Set the destination
  double destinationLatitude = 37.774929;
  double destinationLongitude = -122.419418;

  // Calculate the distance to the destination
  double distance = sqrt(pow(destinationLatitude - gpsData->latitude, 2) + pow(destinationLongitude - gpsData->longitude, 2));

  // Calculate the time to reach the destination
  double timeToDestination = distance / gpsData->speed;

  // Start the navigation loop
  while (currentTime < timeToDestination) {
    // Update the GPS data
    gpsData->latitude += (destinationLatitude - gpsData->latitude) / timeToDestination;
    gpsData->longitude += (destinationLongitude - gpsData->longitude) / timeToDestination;
    gpsData->speed = distance / timeToDestination;
    gpsData->heading = atan2(destinationLatitude - gpsData->latitude, destinationLongitude - gpsData->longitude);

    // Print the GPS data
    printf("Latitude: %f\n", gpsData->latitude);
    printf("Longitude: %f\n", gpsData->longitude);
    printf("Altitude: %f\n", gpsData->altitude);
    printf("Speed: %f\n", gpsData->speed);
    printf("Heading: %f\n", gpsData->heading);

    // Update the current time
    currentTime = time(NULL);
  }

  // Print the arrival message
  printf("You have arrived at your destination!\n");
}

// Main function
int main() {
  // Create a GPS data structure
  GPSData gpsData;

  // Set the destination
  char destination[] = "San Francisco, CA";

  // Start the navigation simulation
  navigate(&gpsData, destination);

  return 0;
}