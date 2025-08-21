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

int current_light = RED_LIGHT;
sem_t light_semaphore;

void *traffic_light_controller(void *arg) {
    int i = 0;
    while(1) {
        sem_wait(&light_semaphore);
        switch(current_light) {
            case RED_LIGHT:
                printf("Red light on\n");
                break;
            case YELLOW_LIGHT:
                printf("Yellow light on\n");
                break;
            case GREEN_LIGHT:
                printf("Green light on\n");
                break;
            case PEDESTRIAN_LIGHT:
                printf("Pedestrian light on\n");
                break;
            default:
                printf("Invalid light\n");
        }
        sleep(1);
        sem_post(&light_semaphore);
        i++;
        if(i == 10) {
            current_light = (current_light + 1) % 4;
            i = 0;
        }
    }
    return NULL;
}

int main() {
    pthread_t thread_id;
    int rc;

    rc = sem_init(&light_semaphore, 0, 1);
    if(rc!= 0) {
        printf("Error initializing semaphore\n");
        exit(1);
    }

    rc = pthread_create(&thread_id, NULL, traffic_light_controller, NULL);
    if(rc!= 0) {
        printf("Error creating thread\n");
        exit(1);
    }

    printf("Press enter to stop traffic light controller\n");
    getchar();

    rc = sem_destroy(&light_semaphore);
    if(rc!= 0) {
        printf("Error destroying semaphore\n");
        exit(1);
    }

    rc = pthread_join(thread_id, NULL);
    if(rc!= 0) {
        printf("Error joining thread\n");
        exit(1);
    }

    return 0;
}