//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define NUM_LIGHTS 4
#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2
#define PEDESTRIAN_LIGHT 3

sem_t light_sem[NUM_LIGHTS];
int curr_light = RED_LIGHT;
int curr_pedestrian_light = PEDESTRIAN_LIGHT;

void init_semaphores() {
    sem_init(&light_sem[RED_LIGHT], 0, 1);
    sem_init(&light_sem[YELLOW_LIGHT], 0, 1);
    sem_init(&light_sem[GREEN_LIGHT], 0, 1);
    sem_init(&light_sem[PEDESTRIAN_LIGHT], 0, 1);
}

void change_light(int new_light) {
    sem_wait(&light_sem[curr_light]);
    curr_light = new_light;
    sem_post(&light_sem[new_light]);
}

void change_pedestrian_light() {
    sem_wait(&light_sem[curr_pedestrian_light]);
    curr_pedestrian_light = (curr_pedestrian_light + 1) % NUM_LIGHTS;
    sem_post(&light_sem[curr_pedestrian_light]);
}

void* traffic_light_controller(void* arg) {
    int i;

    for (i = 0; i < NUM_LIGHTS; i++) {
        change_light(RED_LIGHT);
        printf("Light is red\n");
        sleep(1);

        change_light(GREEN_LIGHT);
        printf("Light is green\n");
        sleep(2);

        change_light(YELLOW_LIGHT);
        printf("Light is yellow\n");
        sleep(1);

        change_light(RED_LIGHT);
        printf("Light is red\n");
        sleep(1);
    }

    pthread_exit(NULL);
}

void* pedestrian_light_controller(void* arg) {
    int i;

    for (i = 0; i < NUM_LIGHTS; i++) {
        change_pedestrian_light();
        printf("Pedestrian light is %d\n", curr_pedestrian_light);
        sleep(1);
    }

    pthread_exit(NULL);
}

int main() {
    pthread_t t1, t2;

    init_semaphores();

    pthread_create(&t1, NULL, traffic_light_controller, NULL);
    pthread_create(&t2, NULL, pedestrian_light_controller, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    return 0;
}