//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include <pthread.h>

#define RED 0
#define YELLOW 1
#define GREEN 2

// Structure for each traffic light
typedef struct {
  int state;
  pthread_cond_t cond;
  pthread_mutex_t lock;
} traffic_light;

// Array of traffic lights
traffic_light traffic_lights[3];

// Function to initialize a traffic light
void init_traffic_light(traffic_light *light) {
  light->state = RED;
  pthread_cond_init(&light->cond, NULL);
  pthread_mutex_init(&light->lock, NULL);
}

// Function to change the state of a traffic light
void change_light_state(traffic_light *light, int new_state) {
  pthread_mutex_lock(&light->lock);
  light->state = new_state;
  pthread_cond_broadcast(&light->cond);
  pthread_mutex_unlock(&light->lock);
}

// Function to wait for a traffic light to change state
void wait_for_light_change(traffic_light *light) {
  pthread_mutex_lock(&light->lock);
  while (light->state != GREEN) {
    pthread_cond_wait(&light->cond, &light->lock);
  }
  pthread_mutex_unlock(&light->lock);
}

// Function to simulate the traffic light controller
void *traffic_light_controller(void *arg) {
  int i;

  // Initialize the traffic lights
  for (i = 0; i < 3; i++) {
    init_traffic_light(&traffic_lights[i]);
  }

  // Main loop
  while (true) {
    // Red light for 3 seconds
    change_light_state(&traffic_lights[0], RED);
    change_light_state(&traffic_lights[1], RED);
    sleep(3);

    // Yellow light for 1 second
    change_light_state(&traffic_lights[0], YELLOW);
    change_light_state(&traffic_lights[1], YELLOW);
    sleep(1);

    // Green light for 5 seconds
    change_light_state(&traffic_lights[0], GREEN);
    change_light_state(&traffic_lights[1], GREEN);
    sleep(5);

    // Amber light for 1 second
    change_light_state(&traffic_lights[0], YELLOW);
    change_light_state(&traffic_lights[1], YELLOW);
    sleep(1);
  }

  return NULL;
}

// Function to simulate a car
void *car(void *arg) {
  int i;

  // Drive through the intersection
  for (i = 0; i < 3; i++) {
    wait_for_light_change(&traffic_lights[i]);
    printf("Car %d driving through intersection.\n", (int)arg);
  }

  return NULL;
}

// Main function
int main() {
  pthread_t controller_thread, car_threads[10];
  int i;

  // Create the traffic light controller thread
  pthread_create(&controller_thread, NULL, traffic_light_controller, NULL);

  // Create the car threads
  for (i = 0; i < 10; i++) {
    pthread_create(&car_threads[i], NULL, car, (void *)i);
  }

  // Join the threads
  pthread_join(controller_thread, NULL);
  for (i = 0; i < 10; i++) {
    pthread_join(car_threads[i], NULL);
  }

  return 0;
}