//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4

#define LIGHT_CHANGE_DELAY 5 // in seconds

sem_t light_semaphore;
int current_light = RED_LIGHT;

void *traffic_light_controller(void *arg) {
    while (1) {
        if (current_light == RED_LIGHT) {
            printf("Red light is on\n");
            sleep(LIGHT_CHANGE_DELAY);
            current_light = GREEN_LIGHT;
        } else if (current_light == GREEN_LIGHT) {
            printf("Green light is on\n");
            sleep(LIGHT_CHANGE_DELAY);
            current_light = YELLOW_LIGHT;
        } else if (current_light == YELLOW_LIGHT) {
            printf("Yellow light is on\n");
            sleep(LIGHT_CHANGE_DELAY);
            current_light = RED_LIGHT;
        }
    }
    return NULL;
}

void *pedestrian_light_controller(void *arg) {
    while (1) {
        if (current_light == GREEN_LIGHT) {
            printf("Pedestrian light is red\n");
        } else {
            printf("Pedestrian light is green\n");
        }
        sleep(LIGHT_CHANGE_DELAY);
    }
    return NULL;
}

int main() {
    pthread_t traffic_thread, pedestrian_thread;

    sem_init(&light_semaphore, 0, 1);

    pthread_create(&traffic_thread, NULL, &traffic_light_controller, NULL);
    pthread_create(&pedestrian_thread, NULL, &pedestrian_light_controller, NULL);

    pthread_join(traffic_thread, NULL);
    pthread_join(pedestrian_thread, NULL);

    return 0;
}