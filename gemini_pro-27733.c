//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>

// Define the different traffic light states
#define RED 0
#define YELLOW 1
#define GREEN 2

// Define the different directions of traffic
#define NORTH 0
#define EAST 1
#define SOUTH 2
#define WEST 3

// Define the maximum number of cars that can be waiting in each direction
#define MAX_CARS 5

// Create a mutex to protect the shared data
pthread_mutex_t mutex;

// Create a condition variable to signal when the traffic light has changed
pthread_cond_t cond;

// Create an array to store the number of cars waiting in each direction
int cars_waiting[4];

// Create an array to store the current state of each traffic light
int traffic_light_state[4];

// Create a function to initialize the traffic light controller
void init_traffic_light_controller() {
  // Initialize the mutex and condition variable
  pthread_mutex_init(&mutex, NULL);
  pthread_cond_init(&cond, NULL);

  // Initialize the number of cars waiting in each direction
  for (int i = 0; i < 4; i++) {
    cars_waiting[i] = 0;
  }

  // Initialize the current state of each traffic light
  for (int i = 0; i < 4; i++) {
    traffic_light_state[i] = RED;
  }
}

// Create a function to handle the north direction of traffic
void *north_traffic_handler(void *arg) {
  while (true) {
    // Acquire the mutex
    pthread_mutex_lock(&mutex);

    // Wait until there are cars waiting in the north direction and the traffic light is green
    while (cars_waiting[NORTH] == 0 || traffic_light_state[NORTH] != GREEN) {
      pthread_cond_wait(&cond, &mutex);
    }

    // Change the traffic light to yellow
    traffic_light_state[NORTH] = YELLOW;

    // Sleep for 1 second
    sleep(1);

    // Change the traffic light to red
    traffic_light_state[NORTH] = RED;

    // Signal that the traffic light has changed
    pthread_cond_broadcast(&cond);

    // Release the mutex
    pthread_mutex_unlock(&mutex);
  }

  return NULL;
}

// Create a function to handle the east direction of traffic
void *east_traffic_handler(void *arg) {
  while (true) {
    // Acquire the mutex
    pthread_mutex_lock(&mutex);

    // Wait until there are cars waiting in the east direction and the traffic light is green
    while (cars_waiting[EAST] == 0 || traffic_light_state[EAST] != GREEN) {
      pthread_cond_wait(&cond, &mutex);
    }

    // Change the traffic light to yellow
    traffic_light_state[EAST] = YELLOW;

    // Sleep for 1 second
    sleep(1);

    // Change the traffic light to red
    traffic_light_state[EAST] = RED;

    // Signal that the traffic light has changed
    pthread_cond_broadcast(&cond);

    // Release the mutex
    pthread_mutex_unlock(&mutex);
  }

  return NULL;
}

// Create a function to handle the south direction of traffic
void *south_traffic_handler(void *arg) {
  while (true) {
    // Acquire the mutex
    pthread_mutex_lock(&mutex);

    // Wait until there are cars waiting in the south direction and the traffic light is green
    while (cars_waiting[SOUTH] == 0 || traffic_light_state[SOUTH] != GREEN) {
      pthread_cond_wait(&cond, &mutex);
    }

    // Change the traffic light to yellow
    traffic_light_state[SOUTH] = YELLOW;

    // Sleep for 1 second
    sleep(1);

    // Change the traffic light to red
    traffic_light_state[SOUTH] = RED;

    // Signal that the traffic light has changed
    pthread_cond_broadcast(&cond);

    // Release the mutex
    pthread_mutex_unlock(&mutex);
  }

  return NULL;
}

// Create a function to handle the west direction of traffic
void *west_traffic_handler(void *arg) {
  while (true) {
    // Acquire the mutex
    pthread_mutex_lock(&mutex);

    // Wait until there are cars waiting in the west direction and the traffic light is green
    while (cars_waiting[WEST] == 0 || traffic_light_state[WEST] != GREEN) {
      pthread_cond_wait(&cond, &mutex);
    }

    // Change the traffic light to yellow
    traffic_light_state[WEST] = YELLOW;

    // Sleep for 1 second
    sleep(1);

    // Change the traffic light to red
    traffic_light_state[WEST] = RED;

    // Signal that the traffic light has changed
    pthread_cond_broadcast(&cond);

    // Release the mutex
    pthread_mutex_unlock(&mutex);
  }

  return NULL;
}

// Create a function to simulate a car arriving in a particular direction
void car_arrives(int direction) {
  // Acquire the mutex
  pthread_mutex_lock(&mutex);

  // Increment the number of cars waiting in the specified direction
  cars_waiting[direction]++;

  // Signal that a car has arrived
  pthread_cond_broadcast(&cond);

  // Release the mutex
  pthread_mutex_unlock(&mutex);
}

// Create a function to simulate a car leaving a particular direction
void car_leaves(int direction) {
  // Acquire the mutex
  pthread_mutex_lock(&mutex);

  // Decrement the number of cars waiting in the specified direction
  cars_waiting[direction]--;

  // Signal that a car has left
  pthread_cond_broadcast(&cond);

  // Release the mutex
  pthread_mutex_unlock(&mutex);
}

// Create a function to main the traffic light controller
int main() {
  // Initialize the traffic light controller
  init_traffic_light_controller();

  // Create the threads to handle the different directions of traffic
  pthread_t north_thread;
  pthread_t east_thread;
  pthread_t south_thread;
  pthread_t west_thread;

  pthread_create(&north_thread, NULL, north_traffic_handler, NULL);
  pthread_create(&east_thread, NULL, east_traffic_handler, NULL);
  pthread_create(&south_thread, NULL, south_traffic_handler, NULL);
  pthread_create(&west_thread, NULL, west_traffic_handler, NULL);

  // Simulate cars arriving and leaving in different directions
  while (true) {
    int direction = rand() % 4;
    int action = rand() % 2;

    if (action == 0) {
      car_arrives(direction);
    } else {
      car_leaves(direction);
    }

    // Sleep for a random amount of time
    sleep(rand() % 5);
  }

  // Join the threads
  pthread_join(north_thread, NULL);
  pthread_join(east_thread, NULL);
  pthread_join(south_thread, NULL);
  pthread_join(west_thread, NULL);

  return 0;
}