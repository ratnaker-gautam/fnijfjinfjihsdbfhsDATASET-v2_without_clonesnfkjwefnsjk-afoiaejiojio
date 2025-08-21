//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>

#define RED_DURATION 10
#define YELLOW_DURATION 2
#define GREEN_DURATION 8

sem_t traffic_light;

void* red_light(void* arg) {
    while (1) {
        printf("Traffic Light: RED\n");
        sleep(RED_DURATION);
        sem_post(&traffic_light);
    }
    return NULL;
}

void* yellow_light(void* arg) {
    while (1) {
        sem_wait(&traffic_light);
        printf("Traffic Light: YELLOW\n");
        sleep(YELLOW_DURATION);
        sem_post(&traffic_light);
    }
    return NULL;
}

void* green_light(void* arg) {
    while (1) {
        sem_wait(&traffic_light);
        printf("Traffic Light: GREEN\n");
        sleep(GREEN_DURATION);
        sem_post(&traffic_light);
    }
    return NULL;
}

int main() {
    pthread_t red_thread, yellow_thread, green_thread;

    // Initialize semaphore
    sem_init(&traffic_light, 0, 0);

    // Create traffic light threads
    pthread_create(&red_thread, NULL, red_light, NULL);
    pthread_create(&yellow_thread, NULL, yellow_light, NULL);
    pthread_create(&green_thread, NULL, green_light, NULL);

    // Join threads (this will actually run indefinitely; it's just for structure)
    pthread_join(red_thread, NULL);
    pthread_join(yellow_thread, NULL);
    pthread_join(green_thread, NULL);

    // Cleanup semaphores - this code won't be reached in this example
    sem_destroy(&traffic_light);

    return 0;
}