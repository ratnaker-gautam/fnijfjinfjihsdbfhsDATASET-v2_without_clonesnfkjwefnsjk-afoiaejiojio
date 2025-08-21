//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#include <pthread.h>

#define NUM_TRAFFIC_LIGHTS 4
#define MIN_GREEN_TIME 10
#define MAX_GREEN_TIME 30
#define MIN_YELLOW_TIME 3
#define MAX_YELLOW_TIME 5
#define MIN_RED_TIME 10
#define MAX_RED_TIME 20
#define NUM_CARS 10
#define MAX_CAR_SPEED 10

typedef enum {
  GREEN,
  YELLOW,
  RED
} TrafficLightState;

typedef struct {
  int id;
  TrafficLightState state;
  int time_left;
  pthread_mutex_t lock;
} TrafficLight;

typedef struct {
  int id;
  int speed;
  int position;
  pthread_mutex_t lock;
} Car;

TrafficLight traffic_lights[NUM_TRAFFIC_LIGHTS];
Car cars[NUM_CARS];

void *traffic_light_controller(void *arg) {
  TrafficLight *traffic_light = (TrafficLight *)arg;

  while (true) {
    pthread_mutex_lock(&traffic_light->lock);

    switch (traffic_light->state) {
      case GREEN:
        // Decrement the green time left.
        traffic_light->time_left--;

        // If the green time has expired, switch to yellow.
        if (traffic_light->time_left == 0) {
          traffic_light->state = YELLOW;
          traffic_light->time_left = rand() % (MAX_YELLOW_TIME - MIN_YELLOW_TIME + 1) + MIN_YELLOW_TIME;
        }
        break;

      case YELLOW:
        // Decrement the yellow time left.
        traffic_light->time_left--;

        // If the yellow time has expired, switch to red.
        if (traffic_light->time_left == 0) {
          traffic_light->state = RED;
          traffic_light->time_left = rand() % (MAX_RED_TIME - MIN_RED_TIME + 1) + MIN_RED_TIME;
        }
        break;

      case RED:
        // Decrement the red time left.
        traffic_light->time_left--;

        // If the red time has expired, switch to green.
        if (traffic_light->time_left == 0) {
          traffic_light->state = GREEN;
          traffic_light->time_left = rand() % (MAX_GREEN_TIME - MIN_GREEN_TIME + 1) + MIN_GREEN_TIME;
        }
        break;
    }

    pthread_mutex_unlock(&traffic_light->lock);
  }

  return NULL;
}

void *car_controller(void *arg) {
  Car *car = (Car *)arg;

  while (true) {
    pthread_mutex_lock(&car->lock);

    // Move the car forward by its speed.
    car->position += car->speed;

    // Check if the car has reached a traffic light.
    for (int i = 0; i < NUM_TRAFFIC_LIGHTS; i++) {
      if (car->position == traffic_lights[i].id) {
        // If the traffic light is green, let the car pass through.
        if (traffic_lights[i].state == GREEN) {
          car->position++;
        }
        // If the traffic light is yellow, let the car pass through if it is already in the intersection.
        else if (traffic_lights[i].state == YELLOW && car->position > traffic_lights[i].id) {
          car->position++;
        }
        // If the traffic light is red, stop the car.
        else if (traffic_lights[i].state == RED) {
          car->position--;
        }
      }
    }

    pthread_mutex_unlock(&car->lock);
  }

  return NULL;
}

int main() {
  // Initialize the random number generator.
  srand(time(NULL));

  // Initialize the traffic lights.
  for (int i = 0; i < NUM_TRAFFIC_LIGHTS; i++) {
    traffic_lights[i].id = i;
    traffic_lights[i].state = GREEN;
    traffic_lights[i].time_left = rand() % (MAX_GREEN_TIME - MIN_GREEN_TIME + 1) + MIN_GREEN_TIME;
    pthread_mutex_init(&traffic_lights[i].lock, NULL);
  }

  // Initialize the cars.
  for (int i = 0; i < NUM_CARS; i++) {
    cars[i].id = i;
    cars[i].speed = rand() % MAX_CAR_SPEED + 1;
    cars[i].position = 0;
    pthread_mutex_init(&cars[i].lock, NULL);
  }

  // Create the traffic light controller threads.
  pthread_t traffic_light_controller_threads[NUM_TRAFFIC_LIGHTS];
  for (int i = 0; i < NUM_TRAFFIC_LIGHTS; i++) {
    pthread_create(&traffic_light_controller_threads[i], NULL, traffic_light_controller, &traffic_lights[i]);
  }

  // Create the car controller threads.
  pthread_t car_controller_threads[NUM_CARS];
  for (int i = 0; i < NUM_CARS; i++) {
    pthread_create(&car_controller_threads[i], NULL, car_controller, &cars[i]);
  }

  // Join the traffic light controller threads.
  for (int i = 0; i < NUM_TRAFFIC_LIGHTS; i++) {
    pthread_join(traffic_light_controller_threads[i], NULL);
  }

  // Join the car controller threads.
  for (int i = 0; i < NUM_CARS; i++) {
    pthread_join(car_controller_threads[i], NULL);
  }

  return 0;
}