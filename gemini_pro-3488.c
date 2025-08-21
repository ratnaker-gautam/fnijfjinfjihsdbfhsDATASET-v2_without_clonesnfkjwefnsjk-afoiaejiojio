//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <semaphore.h>

// Traffic light states
#define RED 0
#define YELLOW 1
#define GREEN 2

// Time durations for each state
#define RED_DURATION 5
#define YELLOW_DURATION 2
#define GREEN_DURATION 10

// Semaphore for each direction
sem_t north_sem;
sem_t east_sem;
sem_t south_sem;
sem_t west_sem;

// Traffic light state
int north_state = RED;
int east_state = RED;
int south_state = RED;
int west_state = RED;

// Function to change the state of the traffic light
void *change_light(void *arg) {
  int state = *(int *)arg;
  int duration = 0;

  while (1) {
    switch (state) {
      case RED:
        duration = RED_DURATION;
        break;
      case YELLOW:
        duration = YELLOW_DURATION;
        break;
      case GREEN:
        duration = GREEN_DURATION;
        break;
    }

    // Wait for the duration of the state
    sleep(duration);

    // Increment the state
    state++;
    if (state > GREEN) {
      state = RED;
    }

    // Broadcast the new state to all directions
    sem_post(&north_sem);
    sem_post(&east_sem);
    sem_post(&south_sem);
    sem_post(&west_sem);
  }

  return NULL;
}

// Function to simulate a car passing through the intersection
void *car(void *arg) {
  int direction = *(int *)arg;

  while (1) {
    // Wait for the traffic light to turn green
    switch (direction) {
      case 0:
        sem_wait(&north_sem);
        break;
      case 1:
        sem_wait(&east_sem);
        break;
      case 2:
        sem_wait(&south_sem);
        break;
      case 3:
        sem_wait(&west_sem);
        break;
    }

    // Pass through the intersection
    printf("Car %d passing through intersection in direction %d\n", getpid(), direction);

    // Sleep for a random amount of time
    sleep(rand() % 10);

    // Release the semaphore for the next car
    switch (direction) {
      case 0:
        sem_post(&north_sem);
        break;
      case 1:
        sem_post(&east_sem);
        break;
      case 2:
        sem_post(&south_sem);
        break;
      case 3:
        sem_post(&west_sem);
        break;
    }
  }

  return NULL;
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the semaphores
  sem_init(&north_sem, 0, 0);
  sem_init(&east_sem, 0, 0);
  sem_init(&south_sem, 0, 0);
  sem_init(&west_sem, 0, 0);

  // Create the thread for changing the traffic light
  pthread_t change_light_thread;
  pthread_create(&change_light_thread, NULL, change_light, &north_state);

  // Create the threads for the cars
  pthread_t car_threads[4];
  for (int i = 0; i < 4; i++) {
    pthread_create(&car_threads[i], NULL, car, &i);
  }

  // Join the threads
  pthread_join(change_light_thread, NULL);
  for (int i = 0; i < 4; i++) {
    pthread_join(car_threads[i], NULL);
  }

  // Destroy the semaphores
  sem_destroy(&north_sem);
  sem_destroy(&east_sem);
  sem_destroy(&south_sem);
  sem_destroy(&west_sem);

  return 0;
}