//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define NUM_SEMAPHORES 3
#define NUM_THREADS 3
#define RED_LIGHT_DURATION 5
#define GREEN_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 3
#define PEDESTRIAN_LIGHT_DURATION 10

int light_state = 0;
int pedestrian_light_state = 0;

sem_t semaphores[NUM_SEMAPHORES];

void init_semaphores() {
    int i;
    for (i = 0; i < NUM_SEMAPHORES; i++) {
        sem_init(&semaphores[i], 0, 0);
    }
}

void *traffic_light_controller(void *arg) {
    int i;
    for (;;) {
        sem_wait(&semaphores[light_state]);
        printf("Light state: %d\n", light_state);

        if (light_state == 0) {
            printf("Green light\n");
            for (i = 0; i < GREEN_LIGHT_DURATION; i++) {
                printf(".");
                sleep(1);
            }
            printf("\n");

            light_state = 1;
        } else if (light_state == 1) {
            printf("Yellow light\n");
            for (i = 0; i < YELLOW_LIGHT_DURATION; i++) {
                printf(".");
                sleep(1);
            }
            printf("\n");

            light_state = 2;
        } else if (light_state == 2) {
            printf("Red light\n");
            for (i = 0; i < RED_LIGHT_DURATION; i++) {
                printf(".");
                sleep(1);
            }
            printf("\n");

            light_state = 0;
        }

        if (pedestrian_light_state == 0) {
            printf("Pedestrian light: green\n");
        } else {
            printf("Pedestrian light: red\n");
        }

        sleep(1);
    }
}

void *pedestrian_light_controller(void *arg) {
    for (;;) {
        sem_wait(&semaphores[light_state]);
        printf("Light state: %d\n", light_state);

        if (light_state == 0) {
            printf("Green light\n");
            for (int i = 0; i < PEDESTRIAN_LIGHT_DURATION; i++) {
                printf(".");
                sleep(1);
            }
            printf("\n");

            pedestrian_light_state = 0;
        } else {
            printf("Red light\n");
            for (int i = 0; i < PEDESTRIAN_LIGHT_DURATION; i++) {
                printf(".");
                sleep(1);
            }
            printf("\n");

            pedestrian_light_state = 1;
        }

        sleep(1);
    }
}

int main() {
    int i;
    pthread_t threads[NUM_THREADS];

    init_semaphores();

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, traffic_light_controller, NULL);
        pthread_create(&threads[i], NULL, pedestrian_light_controller, NULL);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}