//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// GPS data structure
typedef struct {
  double latitude;
  double longitude;
  double speed;
  double heading;
} gps_data_t;

// Global variables
gps_data_t gps_data;
pthread_mutex_t gps_data_mutex;

// Thread function to simulate GPS data acquisition
void *gps_data_acquisition_thread(void *arg) {
  // Initialize random number generator
  srand(time(NULL));

  // Infinite loop to continuously simulate GPS data acquisition
  while (1) {
    // Generate random GPS data
    gps_data.latitude = (rand() % 180) - 90;
    gps_data.longitude = (rand() % 360) - 180;
    gps_data.speed = (rand() % 100) / 10.0;
    gps_data.heading = (rand() % 360);

    // Lock the mutex to protect the shared GPS data
    pthread_mutex_lock(&gps_data_mutex);

    // Update the shared GPS data
    gps_data = gps_data;

    // Unlock the mutex
    pthread_mutex_unlock(&gps_data_mutex);

    // Sleep for 1 second
    sleep(1);
  }

  // Exit the thread
  pthread_exit(NULL);
}

// Thread function to simulate GPS navigation
void *gps_navigation_thread(void *arg) {
  // Infinite loop to continuously simulate GPS navigation
  while (1) {
    // Lock the mutex to protect the shared GPS data
    pthread_mutex_lock(&gps_data_mutex);

    // Get the current GPS data
    gps_data_t gps_data_copy = gps_data;

    // Unlock the mutex
    pthread_mutex_unlock(&gps_data_mutex);

    // Print the current GPS data
    printf("Latitude: %f\n", gps_data_copy.latitude);
    printf("Longitude: %f\n", gps_data_copy.longitude);
    printf("Speed: %f km/h\n", gps_data_copy.speed);
    printf("Heading: %f degrees\n", gps_data_copy.heading);

    // Sleep for 1 second
    sleep(1);
  }

  // Exit the thread
  pthread_exit(NULL);
}

// Main function
int main() {
  // Initialize the mutex
  pthread_mutex_init(&gps_data_mutex, NULL);

  // Create the GPS data acquisition thread
  pthread_t gps_data_acquisition_thread_id;
  pthread_create(&gps_data_acquisition_thread_id, NULL, gps_data_acquisition_thread, NULL);

  // Create the GPS navigation thread
  pthread_t gps_navigation_thread_id;
  pthread_create(&gps_navigation_thread_id, NULL, gps_navigation_thread, NULL);

  // Join the threads
  pthread_join(gps_data_acquisition_thread_id, NULL);
  pthread_join(gps_navigation_thread_id, NULL);

  // Destroy the mutex
  pthread_mutex_destroy(&gps_data_mutex);

  return 0;
}