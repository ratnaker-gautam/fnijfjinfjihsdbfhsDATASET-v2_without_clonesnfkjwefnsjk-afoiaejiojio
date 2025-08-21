//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

// Semaphores to control access to the traffic light
sem_t redLight, yellowLight, greenLight;

// Function to simulate the red light
void *redLightThread(void *arg) {
  while (1) {
    // Acquire the semaphore for the red light
    sem_wait(&redLight);

    // Display the red light
    printf("\033[0;31mRED LIGHT ON\033[0m\n");

    // Wait for 3 seconds
    sleep(3);

    // Release the semaphore for the red light
    sem_post(&redLight);
  }
}

// Function to simulate the yellow light
void *yellowLightThread(void *arg) {
  while (1) {
    // Acquire the semaphore for the yellow light
    sem_wait(&yellowLight);

    // Display the yellow light
    printf("\033[0;33mYELLOW LIGHT ON\033[0m\n");

    // Wait for 1 second
    sleep(1);

    // Release the semaphore for the yellow light
    sem_post(&yellowLight);
  }
}

// Function to simulate the green light
void *greenLightThread(void *arg) {
  while (1) {
    // Acquire the semaphore for the green light
    sem_wait(&greenLight);

    // Display the green light
    printf("\033[0;32mGREEN LIGHT ON\033[0m\n");

    // Wait for 5 seconds
    sleep(5);

    // Release the semaphore for the green light
    sem_post(&greenLight);
  }
}

int main() {
  // Initialize the semaphores
  sem_init(&redLight, 0, 1);
  sem_init(&yellowLight, 0, 0);
  sem_init(&greenLight, 0, 0);

  // Create the threads
  pthread_t redLightThreadId, yellowLightThreadId, greenLightThreadId;
  pthread_create(&redLightThreadId, NULL, redLightThread, NULL);
  pthread_create(&yellowLightThreadId, NULL, yellowLightThread, NULL);
  pthread_create(&greenLightThreadId, NULL, greenLightThread, NULL);

  // Join the threads
  pthread_join(redLightThreadId, NULL);
  pthread_join(yellowLightThreadId, NULL);
  pthread_join(greenLightThreadId, NULL);

  // Destroy the semaphores
  sem_destroy(&redLight);
  sem_destroy(&yellowLight);
  sem_destroy(&greenLight);

  return 0;
}