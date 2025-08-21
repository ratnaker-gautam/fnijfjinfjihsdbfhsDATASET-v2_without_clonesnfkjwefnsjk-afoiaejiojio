//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <semaphore.h>

#define RED_LIGHT 0
#define GREEN_LIGHT 1
#define YELLOW_LIGHT 2
#define PEDESTRIAN_LIGHT 3

#define SECONDS_PER_CYCLE 60
#define SECONDS_PER_GREEN_LIGHT 30
#define SECONDS_PER_YELLOW_LIGHT 5

sem_t traffic_light_semaphore;
int current_light = RED_LIGHT;
int pedestrian_light = RED_LIGHT;

void *traffic_light_controller(void *arg) {
    while (1) {
        sem_wait(&traffic_light_semaphore);

        if (current_light == RED_LIGHT) {
            printf("Traffic light is red\n");
            current_light = GREEN_LIGHT;
            pedestrian_light = RED_LIGHT;
        } else if (current_light == GREEN_LIGHT) {
            printf("Traffic light is green\n");
            current_light = YELLOW_LIGHT;
            pedestrian_light = RED_LIGHT;
        } else if (current_light == YELLOW_LIGHT) {
            printf("Traffic light is yellow\n");
            current_light = RED_LIGHT;
            pedestrian_light = GREEN_LIGHT;
        } else if (current_light == PEDESTRIAN_LIGHT) {
            printf("Pedestrian light is red\n");
            current_light = GREEN_LIGHT;
            pedestrian_light = RED_LIGHT;
        }

        sem_post(&traffic_light_semaphore);

        sleep(1);
    }

    return NULL;
}

int main() {
    pthread_t traffic_light_thread_id;
    int ret;

    ret = sem_init(&traffic_light_semaphore, 0, 1);
    if (ret!= 0) {
        printf("Error initializing semaphore\n");
        exit(1);
    }

    ret = pthread_create(&traffic_light_thread_id, NULL, traffic_light_controller, NULL);
    if (ret!= 0) {
        printf("Error creating traffic light controller thread\n");
        exit(1);
    }

    while (1) {
        sleep(SECONDS_PER_CYCLE);
        current_light = RED_LIGHT;
        pedestrian_light = RED_LIGHT;
    }

    return 0;
}