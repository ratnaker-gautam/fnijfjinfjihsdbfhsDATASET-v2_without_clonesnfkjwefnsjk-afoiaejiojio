//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_CARS 100
#define ROAD_LENGTH 100
#define SEM_COUNT 4
#define THREAD_COUNT 4

struct car {
    int id;
    int x;
    int speed;
    int direction;
};

struct road {
    int length;
    struct car cars[MAX_CARS];
};

struct road road;

sem_t semaphores[SEM_COUNT];

void init_road(void) {
    road.length = ROAD_LENGTH;

    for (int i = 0; i < MAX_CARS; i++) {
        road.cars[i].id = i;
        road.cars[i].x = 0;
        road.cars[i].speed = 1;
        road.cars[i].direction = 1;
    }
}

void init_semaphores(void) {
    for (int i = 0; i < SEM_COUNT; i++) {
        sem_init(&semaphores[i], 0, 0);
    }
}

void *traffic_flow(void *args) {
    int thread_id = *((int *) args);
    int sem_id = thread_id % SEM_COUNT;

    while (1) {
        sem_wait(&semaphores[sem_id]);

        for (int i = 0; i < MAX_CARS; i++) {
            if (road.cars[i].id == thread_id) {
                road.cars[i].x += road.cars[i].speed;

                if (road.cars[i].x >= road.length) {
                    road.cars[i].x = 0;
                    road.cars[i].direction = -1;
                } else if (road.cars[i].x <= 0) {
                    road.cars[i].x = road.length - 1;
                    road.cars[i].direction = 1;
                }
            }
        }

        sem_post(&semaphores[sem_id]);
        usleep(100000);
    }

    return NULL;
}

int main() {
    init_road();
    init_semaphores();

    pthread_t threads[THREAD_COUNT];

    for (int i = 0; i < THREAD_COUNT; i++) {
        pthread_create(&threads[i], NULL, traffic_flow, &i);
    }

    for (int i = 0; i < THREAD_COUNT; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}