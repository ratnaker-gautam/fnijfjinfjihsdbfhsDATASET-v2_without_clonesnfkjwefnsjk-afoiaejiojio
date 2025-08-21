//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4

#define LIGHT_CHANGE_DELAY 3

sem_t light_mutex;
int current_light = RED_LIGHT;
int pedestrian_request = 0;

void init_mutex() {
    sem_init(&light_mutex, 0, 1);
}

void change_light(int new_light) {
    sem_wait(&light_mutex);
    current_light = new_light;
    printf("Current light: %d\n", current_light);
    sleep(LIGHT_CHANGE_DELAY);
    sem_post(&light_mutex);
}

void pedestrian_request_handler() {
    while (1) {
        sem_wait(&light_mutex);
        if (current_light == GREEN_LIGHT && pedestrian_request == 1) {
            printf("Pedestrian request granted\n");
            change_light(YELLOW_LIGHT);
            pedestrian_request = 0;
        }
        sem_post(&light_mutex);
        sleep(LIGHT_CHANGE_DELAY);
    }
}

int main() {
    init_mutex();
    pthread_t thread_id;
    pthread_create(&thread_id, NULL, pedestrian_request_handler, NULL);

    while (1) {
        sem_wait(&light_mutex);
        printf("Light changed to %d\n", current_light);
        switch (current_light) {
            case RED_LIGHT:
                change_light(GREEN_LIGHT);
                break;
            case YELLOW_LIGHT:
                change_light(RED_LIGHT);
                break;
            case GREEN_LIGHT:
                change_light(YELLOW_LIGHT);
                break;
            case PEDESTRIAN_LIGHT:
                change_light(GREEN_LIGHT);
                break;
        }
        sem_post(&light_mutex);
        sleep(LIGHT_CHANGE_DELAY);
    }

    return 0;
}