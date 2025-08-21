//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define MAX_CARS 4
#define MAX_TIME 10
#define RED_TIME 5
#define GREEN_TIME 10
#define YELLOW_TIME 3

enum {
    RED,
    YELLOW,
    GREEN
};

int lights[] = {RED, YELLOW, GREEN, RED};
int current_light = RED;

sem_t car_count;

void initialize() {
    int result;

    result = sem_init(&car_count, 0, 0);
    if (result!= 0) {
        printf("Error initializing semaphore\n");
        exit(1);
    }
}

void add_car() {
    int result;

    result = sem_wait(&car_count);
    if (result!= 0) {
        printf("Error waiting for semaphore\n");
        exit(1);
    }
}

void remove_car() {
    int result;

    result = sem_post(&car_count);
    if (result!= 0) {
        printf("Error posting to semaphore\n");
        exit(1);
    }
}

void change_light() {
    lights[current_light] = (lights[current_light] + 1) % 3;
    current_light = (current_light + 1) % 3;
}

void *traffic_light(void *arg) {
    int i, j;

    for (i = 0; i < MAX_TIME; i++) {
        for (j = 0; j < MAX_CARS; j++) {
            add_car();
            printf("Car %d waiting at red light\n", j);
            sleep(1);
        }
        change_light();
        printf("Light changed to %d\n", lights[current_light]);
        sleep(1);
        for (j = 0; j < MAX_CARS; j++) {
            remove_car();
            printf("Car %d passed through green light\n", j);
            sleep(1);
        }
    }

    return NULL;
}

int main() {
    pthread_t thread_id[MAX_CARS];
    int i;

    srand(time(NULL));

    initialize();

    for (i = 0; i < MAX_CARS; i++) {
        pthread_create(&thread_id[i], NULL, traffic_light, NULL);
        sleep(rand() % 5);
    }

    for (i = 0; i < MAX_CARS; i++) {
        pthread_join(thread_id[i], NULL);
    }

    return 0;
}