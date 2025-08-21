//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the fitness tracker data structure
typedef struct {
  int steps;
  int calories;
  int distance;
} fitness_tracker_data;

// Define the fitness tracker thread function
void *fitness_tracker_thread(void *arg) {
  // Get the fitness tracker data from the argument
  fitness_tracker_data *data = (fitness_tracker_data *)arg;

  // Initialize the fitness tracker data
  data->steps = 0;
  data->calories = 0;
  data->distance = 0;

  // Start the fitness tracker
  while (1) {
    // Simulate taking a step
    data->steps++;

    // Simulate burning calories
    data->calories += 10;

    // Simulate traveling a distance
    data->distance += 0.1;

    // Sleep for a short period of time
    usleep(100000);
  }

  return NULL;
}

// Define the main function
int main(void) {
  // Create the fitness tracker data
  fitness_tracker_data data;

  // Create the fitness tracker thread
  pthread_t thread;
  pthread_create(&thread, NULL, fitness_tracker_thread, &data);

  // Wait for the fitness tracker thread to finish
  pthread_join(thread, NULL);

  // Print the fitness tracker data
  printf("Steps: %d\n", data.steps);
  printf("Calories: %d\n", data.calories);
  printf("Distance: %f\n", data.distance);

  return 0;
}