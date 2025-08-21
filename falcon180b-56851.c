//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2
#define PEDESTRIAN_LIGHT 3
#define NUM_LIGHTS 4

sem_t light_mutex;
int current_light = RED_LIGHT;
int pedestrian_light = PEDESTRIAN_LIGHT;

void change_light(int new_light) {
    sem_wait(&light_mutex);
    current_light = new_light;
    printf("Current light: %d\n", current_light);
    sem_post(&light_mutex);
}

void *traffic_light_controller(void *arg) {
    int i = 0;
    while (1) {
        change_light(RED_LIGHT);
        sleep(1);
        change_light(YELLOW_LIGHT);
        sleep(1);
        change_light(GREEN_LIGHT);
        sleep(5);
        change_light(YELLOW_LIGHT);
        sleep(1);
        change_light(RED_LIGHT);
        sleep(1);
        i++;
        if (i % 10 == 0) {
            change_light(PEDESTRIAN_LIGHT);
            sleep(10);
            change_light(RED_LIGHT);
        }
    }
    return NULL;
}

int main() {
    int i;
    pthread_t thread_id[NUM_LIGHTS];

    sem_init(&light_mutex, 0, 1);

    for (i = 0; i < NUM_LIGHTS; i++) {
        pthread_create(&thread_id[i], NULL, traffic_light_controller, NULL);
    }

    for (i = 0; i < NUM_LIGHTS; i++) {
        pthread_join(thread_id[i], NULL);
    }

    return 0;
}