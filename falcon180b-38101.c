//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define RED 0
#define YELLOW 1
#define GREEN 2

// Mutex for thread synchronization
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable for thread signaling
pthread_cond_t cv = PTHREAD_COND_INITIALIZER;

// Function prototypes
void *traffic_light(void *arg);
void change_light(int light);

int main(int argc, char *argv[]) {
    pthread_t thread_id;

    // Create a thread for each traffic light
    pthread_create(&thread_id, NULL, traffic_light, NULL);

    // Wait for the thread to finish
    pthread_join(thread_id, NULL);

    return 0;
}

// Traffic light function
void *traffic_light(void *arg) {
    int current_light = RED;

    while(1) {
        pthread_mutex_lock(&mutex);

        // Wait for signal to change light
        pthread_cond_wait(&cv, &mutex);

        // Change the light
        change_light(current_light);

        // Signal main thread that light has changed
        pthread_cond_signal(&cv);

        pthread_mutex_unlock(&mutex);

        sleep(1);
    }
}

// Change the current light
void change_light(int light) {
    switch(light) {
        case RED:
            printf("Traffic light is red\n");
            break;
        case YELLOW:
            printf("Traffic light is yellow\n");
            break;
        case GREEN:
            printf("Traffic light is green\n");
            break;
    }
}