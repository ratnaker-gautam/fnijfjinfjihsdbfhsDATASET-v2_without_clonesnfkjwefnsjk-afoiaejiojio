//Falcon2-11B DATASET v1.0 Category: GPS Navigation Simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define RADIUS 10000 // Distance radius in meters
#define DEG2RAD (M_PI/180) // Conversion factor from degrees to radians

struct Position {
  double latitude;
  double longitude;
};

struct Path {
  double distance;
  struct Position start;
  struct Position end;
};

int main() {
  struct Path path;
  struct Position currentPosition;
  struct Position destinationPosition;

  srand(time(0)); // Seed random number generator for different results each time
  double currentLatitude = 0;
  double currentLongitude = 0;
  double destinationLatitude = 0;
  double destinationLongitude = 0;

  // Generate random current position and destination position
  currentLatitude = (double)rand() / RAND_MAX;
  currentLongitude = (double)rand() / RAND_MAX;
  destinationLatitude = (double)rand() / RAND_MAX;
  destinationLongitude = (double)rand() / RAND_MAX;

  // Calculate distance between current and destination position
  path.start.latitude = currentLatitude;
  path.start.longitude = currentLongitude;
  path.end.latitude = destinationLatitude;
  path.end.longitude = destinationLongitude;
  path.distance = sqrt(pow((path.end.latitude - path.start.latitude), 2) + pow((path.end.longitude - path.start.longitude), 2));

  printf("Current Position: %.2f, %.2f\n", currentLatitude, currentLongitude);
  printf("Destination Position: %.2f, %.2f\n", destinationLatitude, destinationLongitude);
  printf("Distance: %.2f meters\n", path.distance);

  // Calculate route based on latitude and longitude
  if (currentLatitude < destinationLatitude) {
    if (currentLongitude < destinationLongitude) {
      // Northern latitude, western longitude
      printf("Route: North\n");
    } else if (currentLongitude > destinationLongitude) {
      // Northern latitude, eastern longitude
      printf("Route: South\n");
    } else {
      // Northern latitude, same longitude
      printf("Route: West\n");
    }
  } else {
    if (currentLongitude < destinationLongitude) {
      // Southern latitude, western longitude
      printf("Route: North\n");
    } else if (currentLongitude > destinationLongitude) {
      // Southern latitude, eastern longitude
      printf("Route: South\n");
    } else {
      // Southern latitude, same longitude
      printf("Route: East\n");
    }
  }

  // Simulate driving
  for (int i = 0; i < 10; i++) {
    // Update current position
    currentLatitude += (double)rand() / RAND_MAX * 0.01 * DEG2RAD;
    currentLongitude += (double)rand() / RAND_MAX * 0.01 * DEG2RAD;

    // Print current position
    printf("Current Position: %.2f, %.2f\n", currentLatitude, currentLongitude);

    // Calculate distance between current and destination position
    path.start.latitude = currentLatitude;
    path.start.longitude = currentLongitude;
    path.end.latitude = destinationLatitude;
    path.end.longitude = destinationLongitude;
    path.distance = sqrt(pow((path.end.latitude - path.start.latitude), 2) + pow((path.end.longitude - path.start.longitude), 2));

    // Update destination position
    destinationLatitude += (double)rand() / RAND_MAX * 0.01 * DEG2RAD;
    destinationLongitude += (double)rand() / RAND_MAX * 0.01 * DEG2RAD;

    // Print destination position
    printf("Destination Position: %.2f, %.2f\n", destinationLatitude, destinationLongitude);
  }

  return 0;
}