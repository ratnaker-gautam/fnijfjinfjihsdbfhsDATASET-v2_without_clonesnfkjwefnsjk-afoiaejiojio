//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4

#define NUM_OF_SECONDS_FOR_RED_LIGHT 10
#define NUM_OF_SECONDS_FOR_YELLOW_LIGHT 5
#define NUM_OF_SECONDS_FOR_GREEN_LIGHT 15
#define NUM_OF_SECONDS_FOR_PEDESTRIAN_LIGHT 10

sem_t light_semaphore;
int current_light = RED_LIGHT;

void *traffic_light_controller(void *arg) {
    while(1) {
        switch(current_light) {
            case RED_LIGHT:
                printf("Red light is on for %d seconds\n", NUM_OF_SECONDS_FOR_RED_LIGHT);
                sleep(NUM_OF_SECONDS_FOR_RED_LIGHT);
                current_light = YELLOW_LIGHT;
                break;
            case YELLOW_LIGHT:
                printf("Yellow light is on for %d seconds\n", NUM_OF_SECONDS_FOR_YELLOW_LIGHT);
                sleep(NUM_OF_SECONDS_FOR_YELLOW_LIGHT);
                current_light = GREEN_LIGHT;
                break;
            case GREEN_LIGHT:
                printf("Green light is on for %d seconds\n", NUM_OF_SECONDS_FOR_GREEN_LIGHT);
                sleep(NUM_OF_SECONDS_FOR_GREEN_LIGHT);
                current_light = PEDESTRIAN_LIGHT;
                break;
            case PEDESTRIAN_LIGHT:
                printf("Pedestrian light is on for %d seconds\n", NUM_OF_SECONDS_FOR_PEDESTRIAN_LIGHT);
                sleep(NUM_OF_SECONDS_FOR_PEDESTRIAN_LIGHT);
                current_light = RED_LIGHT;
                break;
            default:
                printf("Invalid light\n");
        }
        sem_post(&light_semaphore);
    }
}

int main() {
    pthread_t thread_id;
    int ret;
    ret = sem_init(&light_semaphore, 0, 0);
    if(ret!= 0) {
        printf("Error initializing semaphore\n");
        return 1;
    }

    ret = pthread_create(&thread_id, NULL, traffic_light_controller, NULL);
    if(ret!= 0) {
        printf("Error creating thread\n");
        return 1;
    }

    while(1) {
        sem_wait(&light_semaphore);
    }

    return 0;
}