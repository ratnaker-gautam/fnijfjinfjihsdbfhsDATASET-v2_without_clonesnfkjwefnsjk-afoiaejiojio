//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <semaphore.h>
#include <pthread.h>

#define NUM_LIGHTS 4
#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2
#define PEDESTRIAN_LIGHT 3

int light_state[NUM_LIGHTS] = {RED_LIGHT, RED_LIGHT, RED_LIGHT, RED_LIGHT};
int current_light = 0;

sem_t light_sem;
sem_t pedestrian_sem;

void init_semaphores() {
    sem_init(&light_sem, 0, 1);
    sem_init(&pedestrian_sem, 0, 0);
}

void change_light(int new_light) {
    sem_wait(&light_sem);
    light_state[current_light] = new_light;
    current_light = new_light;
    sem_post(&light_sem);
}

void pedestrian_crossing() {
    sem_wait(&pedestrian_sem);
    printf("Pedestrian crossing...\n");
    sleep(3);
    printf("Pedestrian crossing complete.\n");
    sem_post(&pedestrian_sem);
}

void* traffic_light_controller(void* arg) {
    int i;

    srand(time(NULL));

    for (i = 0; i < NUM_LIGHTS; i++) {
        change_light(i);
        sleep(rand() % 5 + 1);
    }

    return NULL;
}

int main() {
    pthread_t thread_id;
    int i;

    init_semaphores();

    for (i = 0; i < NUM_LIGHTS; i++) {
        pthread_create(&thread_id, NULL, traffic_light_controller, NULL);
        sleep(rand() % 5 + 1);
    }

    while (1) {
        pedestrian_crossing();
        sleep(10);
    }

    return 0;
}