//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <semaphore.h>

#define RED_LIGHT_SECONDS 30
#define GREEN_LIGHT_SECONDS 30
#define YELLOW_LIGHT_SECONDS 5
#define NUM_THREADS 3
#define NUM_CYCLES 10

sem_t red_light;
sem_t green_light;

void *traffic_light(void *arg) {
    int i = *(int *) arg;
    for (int j = 0; j < NUM_CYCLES; ++j) {
        if (i == 0) {
            sem_wait(&red_light);
            printf("Red light is on for %d seconds.\n", RED_LIGHT_SECONDS);
            fflush(stdout);
            sleep(RED_LIGHT_SECONDS);
            sem_post(&green_light);
        } else if (i == 1) {
            sem_wait(&green_light);
            printf("Green light is on for %d seconds.\n", GREEN_LIGHT_SECONDS);
            fflush(stdout);
            sleep(GREEN_LIGHT_SECONDS);
            sem_post(&red_light);
        } else {
            sem_wait(&green_light);
            printf("Yellow light is on for %d seconds.\n", YELLOW_LIGHT_SECONDS);
            fflush(stdout);
            sleep(YELLOW_LIGHT_SECONDS);
            sem_post(&red_light);
        }
    }
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int ids[NUM_THREADS];
    srand(time(NULL));
    sem_init(&red_light, 0, 0);
    sem_init(&green_light, 0, 0);
    for (int i = 0; i < NUM_THREADS; ++i) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, traffic_light, &ids[i]);
    }
    for (int i = 0; i < NUM_THREADS; ++i) {
        pthread_join(threads[i], NULL);
    }
    sem_destroy(&red_light);
    sem_destroy(&green_light);
    return 0;
}