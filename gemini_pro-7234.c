//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <unistd.h>

#define RED "\033[31m"
#define YELLOW "\033[33m"
#define GREEN "\033[32m"
#define RESET "\033[0m"

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

int isGreen = 0;
int isYellow = 0;
int isRed = 0;

void *greenLight(void *arg) {
  while (1) {
    pthread_mutex_lock(&mutex);
    while (!isGreen) {
      pthread_cond_wait(&cond, &mutex);
    }
    printf("%s      .-------.\n", GREEN);
    printf("%s     /   o   /|\n", GREEN);
    printf("%s    /_______/o|\n", GREEN);
    printf("%s    | o     | |   \n", GREEN);
    printf("%s    |   o   | |\n", GREEN);
    printf("%s    |     o | |\n", GREEN);
    printf("%s     \-------/  \n", GREEN);
    printf("%s                 \n\n", GREEN);
    sleep(5);
    isGreen = 0;
    isYellow = 1;
    pthread_cond_signal(&cond);
    pthread_mutex_unlock(&mutex);
  }
  return NULL;
}

void *yellowLight(void *arg) {
  while (1) {
    pthread_mutex_lock(&mutex);
    while (!isYellow) {
      pthread_cond_wait(&cond, &mutex);
    }
    printf("%s      .-------.\n", YELLOW);
    printf("%s     /   o   /|\n", YELLOW);
    printf("%s    /_______/o|\n", YELLOW);
    printf("%s    | o     | |   \n", YELLOW);
    printf("%s    |   o   | |\n", YELLOW);
    printf("%s    |     o | |\n", YELLOW);
    printf("%s     \-------/  \n", YELLOW);
    printf("%s                 \n\n", YELLOW);
    sleep(2);
    isYellow = 0;
    isRed = 1;
    pthread_cond_signal(&cond);
    pthread_mutex_unlock(&mutex);
  }
  return NULL;
}

void *redLight(void *arg) {
  while (1) {
    pthread_mutex_lock(&mutex);
    while (!isRed) {
      pthread_cond_wait(&cond, &mutex);
    }
    printf("%s      .-------.\n", RED);
    printf("%s     /   o   /|\n", RED);
    printf("%s    /_______/o|\n", RED);
    printf("%s    | o     | |   \n", RED);
    printf("%s    |   o   | |\n", RED);
    printf("%s    |     o | |\n", RED);
    printf("%s     \-------/  \n", RED);
    printf("%s                 \n\n", RED);
    sleep(7);
    isRed = 0;
    isGreen = 1;
    pthread_cond_signal(&cond);
    pthread_mutex_unlock(&mutex);
  }
  return NULL;
}

int main() {
  srand(time(NULL));

  pthread_t green_light, yellow_light, red_light;

  pthread_create(&green_light, NULL, greenLight, NULL);
  pthread_create(&yellow_light, NULL, yellowLight, NULL);
  pthread_create(&red_light, NULL, redLight, NULL);

  pthread_join(green_light, NULL);
  pthread_join(yellow_light, NULL);
  pthread_join(red_light, NULL);

  return 0;
}