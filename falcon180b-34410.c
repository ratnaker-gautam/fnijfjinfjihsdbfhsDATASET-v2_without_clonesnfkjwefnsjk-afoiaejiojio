//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <semaphore.h>

#define RED_LIGHT_TIME 10
#define YELLOW_LIGHT_TIME 5
#define GREEN_LIGHT_TIME 15
#define TOTAL_LIGHT_TIME (RED_LIGHT_TIME + YELLOW_LIGHT_TIME + GREEN_LIGHT_TIME)

// Define the semaphores
sem_t red_light;
sem_t yellow_light;
sem_t green_light;

// Define the functions for each light
void red_light_on() {
    printf("Red light is on...\n");
    sem_post(&red_light);
    sem_wait(&green_light);
    sem_wait(&yellow_light);
    sleep(RED_LIGHT_TIME);
}

void yellow_light_on() {
    printf("Yellow light is on...\n");
    sem_post(&yellow_light);
    sem_wait(&red_light);
    sem_wait(&green_light);
    sleep(YELLOW_LIGHT_TIME);
}

void green_light_on() {
    printf("Green light is on...\n");
    sem_post(&green_light);
    sem_wait(&yellow_light);
    sem_wait(&red_light);
    sleep(GREEN_LIGHT_TIME);
}

// Define the main function
int main() {
    // Initialize the semaphores
    sem_init(&red_light, 0, 0);
    sem_init(&yellow_light, 0, 0);
    sem_init(&green_light, 0, 0);

    // Create the threads for each light
    pthread_t red_thread, yellow_thread, green_thread;
    pthread_create(&red_thread, NULL, (void *)red_light_on, NULL);
    pthread_create(&yellow_thread, NULL, (void *)yellow_light_on, NULL);
    pthread_create(&green_thread, NULL, (void *)green_light_on, NULL);

    // Wait for all threads to finish
    pthread_join(red_thread, NULL);
    pthread_join(yellow_thread, NULL);
    pthread_join(green_thread, NULL);

    return 0;
}