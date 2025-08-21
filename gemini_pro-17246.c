//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the GPS simulation parameters
#define GPS_UPDATE_RATE 1000 // in milliseconds
#define GPS_ACCURACY 10 // in meters
#define GPS_MAX_SPEED 100 // in km/h

// Define the GPS data structure
typedef struct {
  double latitude;
  double longitude;
  double speed;
  double heading;
} gps_data_t;

// Initialize the GPS simulation
gps_data_t gps_data = {0.0, 0.0, 0.0, 0.0};

// Update the GPS data
void update_gps_data() {
  // Update the latitude and longitude
  gps_data.latitude += (rand() % (2 * GPS_ACCURACY) - GPS_ACCURACY) / 1000000.0;
  gps_data.longitude += (rand() % (2 * GPS_ACCURACY) - GPS_ACCURACY) / 1000000.0;

  // Update the speed
  gps_data.speed += (rand() % (2 * GPS_ACCURACY) - GPS_ACCURACY) / 1000.0;

  // Update the heading
  gps_data.heading += (rand() % (2 * GPS_ACCURACY) - GPS_ACCURACY) / 1000.0;
}

// Print the GPS data
void print_gps_data() {
  printf("Latitude: %.6f\n", gps_data.latitude);
  printf("Longitude: %.6f\n", gps_data.longitude);
  printf("Speed: %.2f km/h\n", gps_data.speed);
  printf("Heading: %.2f degrees\n", gps_data.heading);
}

// Main function
int main() {
  // Initialize the GPS simulation
  srand(time(NULL));
  update_gps_data();

  // Main loop
  while (1) {
    // Update the GPS data
    update_gps_data();

    // Print the GPS data
    print_gps_data();

    // Sleep for the GPS update rate
    sleep(GPS_UPDATE_RATE / 1000);
  }

  return 0;
}