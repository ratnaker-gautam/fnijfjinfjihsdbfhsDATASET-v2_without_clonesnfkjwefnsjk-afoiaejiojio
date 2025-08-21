//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define RED 0
#define YELLOW 1
#define GREEN 2

typedef struct {
  int state;
  sem_t semaphore;
} TrafficLight;

TrafficLight trafficLight;

void *carThread(void *arg) {
  int carId = (int)arg;
  while (1) {
    printf("[Car %d] Waiting for green light...\n", carId);
    sem_wait(&trafficLight.semaphore);
    printf("[Car %d] Driving through intersection...\n", carId);
    sleep(1);
  }
  return NULL;
}

void *trafficLightController(void *arg) {
  while (1) {
    for (int i = 0; i < 3; i++) {
      trafficLight.state = i;
      switch (i) {
        case RED:
          printf("[Traffic Light] Red light on...\n");
          break;
        case YELLOW:
          printf("[Traffic Light] Yellow light on...\n");
          sleep(1);
          break;
        case GREEN:
          printf("[Traffic Light] Green light on...\n");
          sem_post(&trafficLight.semaphore);
          sleep(2);
          break;
      }
    }
  }
  return NULL;
}

int main() {
  pthread_t carThreads[10];
  pthread_t trafficLightControllerThread;

  sem_init(&trafficLight.semaphore, 0, 0);
  trafficLight.state = RED;

  for (int i = 0; i < 10; i++) {
    pthread_create(&carThreads[i], NULL, carThread, (void *)i);
  }
  pthread_create(&trafficLightControllerThread, NULL, trafficLightController, NULL);

  pthread_join(trafficLightControllerThread, NULL);

  for (int i = 0; i < 10; i++) {
    pthread_join(carThreads[i], NULL);
  }

  sem_destroy(&trafficLight.semaphore);

  return 0;
}