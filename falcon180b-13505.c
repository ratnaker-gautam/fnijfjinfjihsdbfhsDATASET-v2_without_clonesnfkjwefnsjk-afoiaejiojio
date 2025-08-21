//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <semaphore.h>
#include <pthread.h>

#define RED_LIGHT 1
#define GREEN_LIGHT 2
#define YELLOW_LIGHT 3
#define PEDESTRIAN_LIGHT 4

#define LIGHT_CHANGE_DELAY 5 // in seconds

// Semaphores for each light
sem_t red_light;
sem_t green_light;
sem_t yellow_light;
sem_t pedestrian_light;

// Function prototypes
void *traffic_light_controller(void *arg);
void change_lights();

int main(int argc, char *argv[]) {
    pthread_t traffic_light_thread;

    // Initialize semaphores
    sem_init(&red_light, 0, 1);
    sem_init(&green_light, 0, 0);
    sem_init(&yellow_light, 0, 0);
    sem_init(&pedestrian_light, 0, 0);

    // Start the traffic light controller thread
    pthread_create(&traffic_light_thread, NULL, traffic_light_controller, NULL);

    // Wait for the traffic light controller thread to finish
    pthread_join(traffic_light_thread, NULL);

    return 0;
}

void *traffic_light_controller(void *arg) {
    while (1) {
        sleep(LIGHT_CHANGE_DELAY);
        change_lights();
    }

    return NULL;
}

void change_lights() {
    // Turn off the current light
    sem_post(&red_light);
    sem_post(&green_light);
    sem_post(&yellow_light);
    sem_post(&pedestrian_light);

    // Wait for a random amount of time
    int random_wait_time = rand() % 5 + 1;
    sleep(random_wait_time);

    // Turn on the next light
    sem_wait(&red_light);
    sem_wait(&pedestrian_light);
}