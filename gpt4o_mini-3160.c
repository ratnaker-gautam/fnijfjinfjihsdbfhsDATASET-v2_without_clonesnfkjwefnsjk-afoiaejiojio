//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <signal.h>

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

void *traffic_light_controller(void *arg);
void change_state(TrafficLight *light, TrafficLightState new_state);
void print_state(TrafficLightState state);

int main() {
    TrafficLight light;
    light.state = RED;
    pthread_mutex_init(&light.lock, NULL);
    pthread_cond_init(&light.cond, NULL);

    pthread_t thread_id;
    if (pthread_create(&thread_id, NULL, traffic_light_controller, (void *)&light) != 0) {
        fprintf(stderr, "Error creating thread\n");
        return EXIT_FAILURE;
    }

    // Allow the controller to run for 30 seconds before shutting it down
    sleep(30);
    pthread_cancel(thread_id);
    pthread_join(thread_id, NULL);

    pthread_mutex_destroy(&light.lock);
    pthread_cond_destroy(&light.cond);
    
    printf("Traffic light simulation ended.\n");
    return EXIT_SUCCESS;
}

void *traffic_light_controller(void *arg) {
    TrafficLight *light = (TrafficLight *)arg;

    while (1) {
        pthread_mutex_lock(&light->lock);

        // Change state to GREEN
        change_state(light, GREEN);
        sleep(10);  // Green light duration

        // Change state to YELLOW
        change_state(light, YELLOW);
        sleep(3);  // Yellow light duration

        // Change state to RED
        change_state(light, RED);
        sleep(10);  // Red light duration

        pthread_mutex_unlock(&light->lock);
    }

    pthread_exit(NULL);
}

void change_state(TrafficLight *light, TrafficLightState new_state) {
    light->state = new_state;
    print_state(new_state);
    pthread_cond_broadcast(&light->cond);
}

void print_state(TrafficLightState state) {
    switch (state) {
        case RED:
            printf("Traffic Light: RED\n");
            break;
        case GREEN:
            printf("Traffic Light: GREEN\n");
            break;
        case YELLOW:
            printf("Traffic Light: YELLOW\n");
            break;
        default:
            printf("Unknown state\n");
            break;
    }
}