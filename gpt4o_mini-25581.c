//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

typedef enum {
    RED,
    GREEN,
    YELLOW
} TrafficLightState;

typedef struct {
    TrafficLightState state;
    pthread_mutex_t lock;
    pthread_cond_t cond;
} TrafficLight;

void *traffic_light_controller(void *arg) {
    TrafficLight *light = (TrafficLight *)arg;

    while (1) {
        // Set Traffic Light to RED
        pthread_mutex_lock(&light->lock);
        light->state = RED;
        printf("Traffic Light: RED\n");
        pthread_cond_broadcast(&light->cond);
        pthread_mutex_unlock(&light->lock);
        sleep(5); // RED for 5 seconds

        // Set Traffic Light to GREEN
        pthread_mutex_lock(&light->lock);
        light->state = GREEN;
        printf("Traffic Light: GREEN\n");
        pthread_cond_broadcast(&light->cond);
        pthread_mutex_unlock(&light->lock);
        sleep(5); // GREEN for 5 seconds

        // Set Traffic Light to YELLOW
        pthread_mutex_lock(&light->lock);
        light->state = YELLOW;
        printf("Traffic Light: YELLOW\n");
        pthread_cond_broadcast(&light->cond);
        pthread_mutex_unlock(&light->lock);
        sleep(2); // YELLOW for 2 seconds
    }
    
    return NULL;
}

void *pedestrian_signal_trainer(void *arg) {
    TrafficLight *light = (TrafficLight *)arg;

    while (1) {
        pthread_mutex_lock(&light->lock);
        while (light->state != GREEN) {
            pthread_cond_wait(&light->cond, &light->lock);
        }
        printf("Pedestrian Signal: WALK!\n");
        sleep(7); // Pedestrians can walk for 7 seconds
        pthread_mutex_unlock(&light->lock);

        pthread_mutex_lock(&light->lock);
        while (light->state == YELLOW) {
            pthread_cond_wait(&light->cond, &light->lock);
        }
        printf("Pedestrian Signal: WAIT!\n");
        pthread_mutex_unlock(&light->lock);
    }
    
    return NULL;
}

int main() {
    TrafficLight light;
    light.state = RED;
    pthread_mutex_init(&light.lock, NULL);
    pthread_cond_init(&light.cond, NULL);

    pthread_t traffic_light_thread;
    pthread_t pedestrian_signal_thread;
    
    // Create threads
    pthread_create(&traffic_light_thread, NULL, traffic_light_controller, (void *)&light);
    pthread_create(&pedestrian_signal_thread, NULL, pedestrian_signal_trainer, (void *)&light);

    // Wait for threads to finish (they won't)
    pthread_join(traffic_light_thread, NULL);
    pthread_join(pedestrian_signal_thread, NULL);

    // Cleanup
    pthread_mutex_destroy(&light.lock);
    pthread_cond_destroy(&light.cond);

    return 0;
}