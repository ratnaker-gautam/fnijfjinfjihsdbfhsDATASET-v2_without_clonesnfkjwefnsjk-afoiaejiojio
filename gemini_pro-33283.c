//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Coordinates of the destination
#define DEST_LAT 37.386151
#define DEST_LON -122.083855

// Current coordinates of the vehicle
double lat = 37.386151;
double lon = -122.083855;

// Mutex to protect shared variables
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Thread function to simulate GPS updates
void *gps_thread(void *arg) {
  while (1) {
    // Acquire the mutex
    pthread_mutex_lock(&mutex);

    // Update the current coordinates
    lat += (rand() % 10) / 1000.0;
    lon += (rand() % 10) / 1000.0;

    // Release the mutex
    pthread_mutex_unlock(&mutex);

    // Sleep for 1 second
    sleep(1);
  }

  return NULL;
}

// Thread function to simulate the driver
void *driver_thread(void *arg) {
  while (1) {
    // Acquire the mutex
    pthread_mutex_lock(&mutex);

    // Calculate the distance to the destination
    double dist = sqrt(pow(lat - DEST_LAT, 2) + pow(lon - DEST_LON, 2));

    // Print the current coordinates and distance to the destination
    printf("Current coordinates: (%f, %f)\n", lat, lon);
    printf("Distance to destination: %f\n", dist);

    // Release the mutex
    pthread_mutex_unlock(&mutex);

    // Sleep for 1 second
    sleep(1);
  }

  return NULL;
}

int main() {
  // Create the GPS and driver threads
  pthread_t gps_tid, driver_tid;
  pthread_create(&gps_tid, NULL, gps_thread, NULL);
  pthread_create(&driver_tid, NULL, driver_thread, NULL);

  // Join the threads
  pthread_join(gps_tid, NULL);
  pthread_join(driver_tid, NULL);

  return 0;
}