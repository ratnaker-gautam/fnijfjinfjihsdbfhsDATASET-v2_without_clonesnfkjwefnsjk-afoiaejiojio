//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <semaphore.h>

#define TRUE 1
#define FALSE 0

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2
#define PEDESTRIAN_LIGHT 3

#define NUM_OF_ROADS 4
#define NUM_OF_LIGHTS 5
#define NUM_OF_PEDESTRIAN_LIGHTS 2
#define DELAY 2

int road_status[NUM_OF_ROADS];
int light_status[NUM_OF_LIGHTS];
int pedestrian_light_status[NUM_OF_PEDESTRIAN_LIGHTS];

sem_t mutex;
sem_t road_sem[NUM_OF_ROADS];

void init_semaphores() {
    sem_init(&mutex, 0, 1);
    for (int i = 0; i < NUM_OF_ROADS; i++) {
        sem_init(&road_sem[i], 0, 1);
    }
}

void lock() {
    sem_wait(&mutex);
}

void unlock() {
    sem_post(&mutex);
}

void road_lock(int road_num) {
    sem_wait(&road_sem[road_num]);
}

void road_unlock(int road_num) {
    sem_post(&road_sem[road_num]);
}

void *traffic_light_controller(void *arg) {
    int road_num = *(int *) arg;

    while (TRUE) {
        lock();
        road_lock(road_num);

        if (road_status[road_num] == RED_LIGHT) {
            light_status[0] = RED_LIGHT;
            light_status[1] = RED_LIGHT;
            light_status[2] = GREEN_LIGHT;
            pedestrian_light_status[0] = RED_LIGHT;
            pedestrian_light_status[1] = RED_LIGHT;
        } else if (road_status[road_num] == YELLOW_LIGHT) {
            light_status[0] = YELLOW_LIGHT;
            light_status[1] = RED_LIGHT;
            light_status[2] = GREEN_LIGHT;
            pedestrian_light_status[0] = RED_LIGHT;
            pedestrian_light_status[1] = RED_LIGHT;
        } else {
            light_status[0] = GREEN_LIGHT;
            light_status[1] = RED_LIGHT;
            light_status[2] = RED_LIGHT;
            pedestrian_light_status[0] = GREEN_LIGHT;
            pedestrian_light_status[1] = RED_LIGHT;
        }

        road_unlock(road_num);
        unlock();

        sleep(DELAY);
    }

    return NULL;
}

int main() {
    init_semaphores();

    pthread_t thread_id[NUM_OF_ROADS];

    for (int i = 0; i < NUM_OF_ROADS; i++) {
        pthread_create(&thread_id[i], NULL, traffic_light_controller, (void *) &i);
    }

    for (int i = 0; i < NUM_OF_ROADS; i++) {
        pthread_join(thread_id[i], NULL);
    }

    return 0;
}