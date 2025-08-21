//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define NUM_LIGHTS 4
#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2
#define LIGHT_DURATION 5 // seconds
#define DELAY 1 // seconds

sem_t light_mutex;
int current_light = RED_LIGHT;

void* change_light(void* arg) {
    int id = *(int*) arg;
    while (1) {
        sem_wait(&light_mutex);
        if (current_light == RED_LIGHT) {
            current_light = YELLOW_LIGHT;
        } else if (current_light == YELLOW_LIGHT) {
            current_light = GREEN_LIGHT;
        } else if (current_light == GREEN_LIGHT) {
            current_light = RED_LIGHT;
        }
        printf("Light %d changed to %d\n", id, current_light);
        sleep(LIGHT_DURATION);
        sem_post(&light_mutex);
        sleep(DELAY);
    }
    return NULL;
}

int main() {
    pthread_t threads[NUM_LIGHTS];
    int ids[NUM_LIGHTS] = {1, 2, 3, 4};

    sem_init(&light_mutex, 0, 1);

    for (int i = 0; i < NUM_LIGHTS; i++) {
        pthread_create(&threads[i], NULL, change_light, &ids[i]);
    }

    for (int i = 0; i < NUM_LIGHTS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}