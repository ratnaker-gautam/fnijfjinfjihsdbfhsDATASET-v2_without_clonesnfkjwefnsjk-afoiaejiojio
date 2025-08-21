//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

#define NUM_THREADS 3
#define RED_LIGHT_TIME 5
#define YELLOW_LIGHT_TIME 1
#define GREEN_LIGHT_TIME 2

pthread_mutex_t lock;
pthread_cond_t cond;

int current_light = 0;  // 0 for red, 1 for yellow, 2 for green

void *traffic_light_controller(void *arg) {
  int light = (int)arg;

  while (1) {
    pthread_mutex_lock(&lock);
    while (current_light != light) {
      pthread_cond_wait(&cond, &lock);
    }

    switch (light) {
      case 0:  // red light
        printf("Red light is on\n");
        sleep(RED_LIGHT_TIME);
        break;
      case 1:  // yellow light
        printf("Yellow light is on\n");
        sleep(YELLOW_LIGHT_TIME);
        break;
      case 2:  // green light
        printf("Green light is on\n");
        sleep(GREEN_LIGHT_TIME);
        break;
    }

    current_light = (current_light + 1) % NUM_THREADS;
    pthread_cond_signal(&cond);
    pthread_mutex_unlock(&lock);
  }

  return NULL;
}

int main() {
  pthread_t threads[NUM_THREADS];

  pthread_mutex_init(&lock, NULL);
  pthread_cond_init(&cond, NULL);

  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_create(&threads[i], NULL, traffic_light_controller, (void *)i);
  }

  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_join(threads[i], NULL);
  }

  pthread_mutex_destroy(&lock);
  pthread_cond_destroy(&cond);

  return 0;
}