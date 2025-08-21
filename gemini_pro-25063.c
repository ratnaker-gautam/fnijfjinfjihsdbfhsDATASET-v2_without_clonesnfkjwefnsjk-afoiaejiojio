//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define RED_LIGHT_DURATION 3
#define YELLOW_LIGHT_DURATION 1
#define GREEN_LIGHT_DURATION 5

#define NUM_INTERSECTIONS 3
#define NUM_THREADS (NUM_INTERSECTIONS * 3)

// Shared data structure to represent the state of the traffic lights
struct traffic_light {
    int state; // 0 = red, 1 = yellow, 2 = green
    pthread_mutex_t mutex;
    pthread_cond_t cond;
};

// Function to initialize a traffic light
void init_traffic_light(struct traffic_light *light) {
    light->state = 0;
    pthread_mutex_init(&light->mutex, NULL);
    pthread_cond_init(&light->cond, NULL);
}

// Function to lock a traffic light
void lock_traffic_light(struct traffic_light *light) {
    pthread_mutex_lock(&light->mutex);
}

// Function to unlock a traffic light
void unlock_traffic_light(struct traffic_light *light) {
    pthread_mutex_unlock(&light->mutex);
}

// Function to wait for a traffic light to change state
void wait_for_traffic_light(struct traffic_light *light, int desired_state) {
    while (light->state != desired_state) {
        pthread_cond_wait(&light->cond, &light->mutex);
    }
}

// Function to change the state of a traffic light
void change_traffic_light(struct traffic_light *light, int new_state) {
    light->state = new_state;
    pthread_cond_broadcast(&light->cond);
}

// Function to simulate the behavior of a traffic light
void *traffic_light_controller(void *arg) {
    struct traffic_light *light = (struct traffic_light *)arg;

    while (1) {
        // Lock the traffic light
        lock_traffic_light(light);

        // Change the state of the traffic light
        switch (light->state) {
            case 0: // Red
                printf("Intersection %d: Red light on\n", (int)arg);
                sleep(RED_LIGHT_DURATION);
                change_traffic_light(light, 1);
                break;
            case 1: // Yellow
                printf("Intersection %d: Yellow light on\n", (int)arg);
                sleep(YELLOW_LIGHT_DURATION);
                change_traffic_light(light, 2);
                break;
            case 2: // Green
                printf("Intersection %d: Green light on\n", (int)arg);
                sleep(GREEN_LIGHT_DURATION);
                change_traffic_light(light, 0);
                break;
        }

        // Unlock the traffic light
        unlock_traffic_light(light);
    }

    return NULL;
}

int main() {
    // Create the traffic lights
    struct traffic_light lights[NUM_INTERSECTIONS];
    for (int i = 0; i < NUM_INTERSECTIONS; i++) {
        init_traffic_light(&lights[i]);
    }

    // Create the threads
    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_INTERSECTIONS; i++) {
        pthread_create(&threads[i * 3], NULL, traffic_light_controller, (void *)i);
        pthread_create(&threads[i * 3 + 1], NULL, traffic_light_controller, (void *)i);
        pthread_create(&threads[i * 3 + 2], NULL, traffic_light_controller, (void *)i);
    }

    // Join the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}