//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Fitness tracker data structure
typedef struct {
  int steps;
  int calories;
  int distance;
} fitness_data_t;

// Thread arguments structure
typedef struct {
  fitness_data_t *data;
  int interval;
} thread_args_t;

// Thread function to collect fitness data
void *fitness_data_thread(void *arg) {
  thread_args_t *args = (thread_args_t *)arg;

  while (1) {
    // Simulate collecting fitness data
    args->data->steps += 100;
    args->data->calories += 50;
    args->data->distance += 1;

    // Sleep for the specified interval
    sleep(args->interval);
  }

  return NULL;
}

// Thread function to display fitness data
void *fitness_data_display_thread(void *arg) {
  fitness_data_t *data = (fitness_data_t *)arg;

  while (1) {
    // Clear the screen
    system("clear");

    // Print the fitness data
    printf("Steps: %d\n", data->steps);
    printf("Calories: %d\n", data->calories);
    printf("Distance: %d\n", data->distance);

    // Sleep for 1 second
    sleep(1);
  }

  return NULL;
}

int main() {
  // Create shared fitness data
  fitness_data_t data = {0, 0, 0};

  // Create thread arguments
  thread_args_t args = {&data, 1};

  // Create fitness data collection thread
  pthread_t data_thread;
  pthread_create(&data_thread, NULL, fitness_data_thread, &args);

  // Create fitness data display thread
  pthread_t display_thread;
  pthread_create(&display_thread, NULL, fitness_data_display_thread, &data);

  // Wait for the threads to finish
  pthread_join(data_thread, NULL);
  pthread_join(display_thread, NULL);

  return 0;
}