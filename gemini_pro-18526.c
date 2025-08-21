//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

#define RED 0
#define YELLOW 1
#define GREEN 2

// Global variables
int current_light = RED;
pthread_mutex_t lock;
pthread_cond_t cond;

// Function to handle the traffic light
void *traffic_light(void *arg) {
  while (1) {
    // Lock the mutex
    pthread_mutex_lock(&lock);

    // Wait until the current light has expired
    while (current_light != RED) {
      pthread_cond_wait(&cond, &lock);
    }

    // Change the current light to yellow
    current_light = YELLOW;

    // Unlock the mutex
    pthread_mutex_unlock(&lock);

    // Sleep for the yellow light duration
    sleep(1);

    // Lock the mutex
    pthread_mutex_lock(&lock);

    // Change the current light to green
    current_light = GREEN;

    // Broadcast to all waiting threads that the green light is on
    pthread_cond_broadcast(&cond);

    // Unlock the mutex
    pthread_mutex_unlock(&lock);

    // Sleep for the green light duration
    sleep(3);

    // Lock the mutex
    pthread_mutex_lock(&lock);

    // Change the current light to yellow
    current_light = YELLOW;

    // Unlock the mutex
    pthread_mutex_unlock(&lock);

    // Sleep for the yellow light duration
    sleep(1);

    // Lock the mutex
    pthread_mutex_lock(&lock);

    // Change the current light to red
    current_light = RED;

    // Unlock the mutex
    pthread_mutex_unlock(&lock);
  }

  return NULL;
}

// Function to handle the cars
void *car(void *arg) {
  while (1) {
    // Lock the mutex
    pthread_mutex_lock(&lock);

    // Wait until the green light is on
    while (current_light != GREEN) {
      pthread_cond_wait(&cond, &lock);
    }

    // Unlock the mutex
    pthread_mutex_unlock(&lock);

    // Drive through the intersection
    printf("Car %d drives through the intersection\n", (int)arg);

    // Sleep for a random amount of time
    sleep(rand() % 3);
  }

  return NULL;
}

int main() {
  // Initialize the mutex and condition variable
  pthread_mutex_init(&lock, NULL);
  pthread_cond_init(&cond, NULL);

  // Create the traffic light thread
  pthread_t traffic_light_thread;
  pthread_create(&traffic_light_thread, NULL, traffic_light, NULL);

  // Create 10 car threads
  pthread_t car_threads[10];
  for (int i = 0; i < 10; i++) {
    pthread_create(&car_threads[i], NULL, car, (void *)i);
  }

  // Join all threads
  pthread_join(traffic_light_thread, NULL);
  for (int i = 0; i < 10; i++) {
    pthread_join(car_threads[i], NULL);
  }

  // Destroy the mutex and condition variable
  pthread_mutex_destroy(&lock);
  pthread_cond_destroy(&cond);

  return 0;
}