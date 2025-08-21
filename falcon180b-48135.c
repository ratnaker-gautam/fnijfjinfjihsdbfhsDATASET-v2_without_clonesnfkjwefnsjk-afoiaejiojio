//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define GREEN_LIGHT 1
#define YELLOW_LIGHT 2
#define RED_LIGHT 3
#define PEDESTRIAN_LIGHT 4
#define NUM_LIGHTS 4
#define LIGHT_DURATION 5

int light_state = GREEN_LIGHT;
int current_light = 0;
int lights[NUM_LIGHTS] = {GREEN_LIGHT, YELLOW_LIGHT, RED_LIGHT, PEDESTRIAN_LIGHT};

sem_t light_sem;

void change_light(int new_light) {
    sem_wait(&light_sem);
    light_state = new_light;
    sem_post(&light_sem);
}

void *traffic_light(void *arg) {
    int i = 0;
    while (1) {
        usleep(LIGHT_DURATION * 1000);
        change_light(lights[i]);
        i = (i + 1) % NUM_LIGHTS;
    }
    return NULL;
}

int main() {
    int i;
    pthread_t threads[NUM_LIGHTS];

    sem_init(&light_sem, 0, 1);

    for (i = 0; i < NUM_LIGHTS; i++) {
        pthread_create(&threads[i], NULL, traffic_light, NULL);
    }

    for (i = 0; i < NUM_LIGHTS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}