//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

// Traffic light states
enum traffic_light_state {
    RED,
    GREEN,
    YELLOW
};

// Car states
enum car_state {
    APPROACHING,
    WAITING,
    LEAVING
};

// Traffic light data
struct traffic_light {
    enum traffic_light_state state;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
};

// Car data
struct car {
    enum car_state state;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
};

// Initialize a traffic light
void traffic_light_init(struct traffic_light *light) {
    light->state = RED;
    pthread_mutex_init(&light->mutex, NULL);
    pthread_cond_init(&light->cond, NULL);
}

// Initialize a car
void car_init(struct car *car) {
    car->state = APPROACHING;
    pthread_mutex_init(&car->mutex, NULL);
    pthread_cond_init(&car->cond, NULL);
}

// Change the traffic light state
void traffic_light_set_state(struct traffic_light *light, enum traffic_light_state state) {
    pthread_mutex_lock(&light->mutex);
    light->state = state;
    pthread_cond_broadcast(&light->cond);
    pthread_mutex_unlock(&light->mutex);
}

// Change the car state
void car_set_state(struct car *car, enum car_state state) {
    pthread_mutex_lock(&car->mutex);
    car->state = state;
    pthread_cond_broadcast(&car->cond);
    pthread_mutex_unlock(&car->mutex);
}

// The traffic light controller thread
void *traffic_light_controller(void *arg) {
    struct traffic_light *light = (struct traffic_light *)arg;

    while (1) {
        // Wait for a car to approach the intersection
        pthread_mutex_lock(&light->mutex);
        while (light->state != RED) {
            pthread_cond_wait(&light->cond, &light->mutex);
        }
        pthread_mutex_unlock(&light->mutex);

        // Change the traffic light to green
        traffic_light_set_state(light, GREEN);

        // Wait for all cars to leave the intersection
        pthread_mutex_lock(&light->mutex);
        while (light->state != YELLOW) {
            pthread_cond_wait(&light->cond, &light->mutex);
        }
        pthread_mutex_unlock(&light->mutex);

        // Change the traffic light to red
        traffic_light_set_state(light, RED);
    }

    return NULL;
}

// The car thread
void *car(void *arg) {
    struct car *car = (struct car *)arg;

    while (1) {
        // Approach the intersection
        car_set_state(car, APPROACHING);

        // Wait for the traffic light to turn green
        pthread_mutex_lock(&car->mutex);
        while (car->state != LEAVING) {
            pthread_cond_wait(&car->cond, &car->mutex);
        }
        pthread_mutex_unlock(&car->mutex);

        // Enter the intersection
        car_set_state(car, WAITING);

        // Wait for the traffic light to turn yellow
        pthread_mutex_lock(&car->mutex);
        while (car->state != LEAVING) {
            pthread_cond_wait(&car->cond, &car->mutex);
        }
        pthread_mutex_unlock(&car->mutex);

        // Leave the intersection
        car_set_state(car, APPROACHING);
    }

    return NULL;
}

int main() {
    // Create the traffic light
    struct traffic_light light;
    traffic_light_init(&light);

    // Create the cars
    struct car cars[10];
    for (int i = 0; i < 10; i++) {
        car_init(&cars[i]);
    }

    // Create the traffic light controller thread
    pthread_t traffic_light_controller_thread;
    pthread_create(&traffic_light_controller_thread, NULL, traffic_light_controller, &light);

    // Create the car threads
    pthread_t car_threads[10];
    for (int i = 0; i < 10; i++) {
        pthread_create(&car_threads[i], NULL, car, &cars[i]);
    }

    // Join the threads
    pthread_join(traffic_light_controller_thread, NULL);
    for (int i = 0; i < 10; i++) {
        pthread_join(car_threads[i], NULL);
    }

    return 0;
}