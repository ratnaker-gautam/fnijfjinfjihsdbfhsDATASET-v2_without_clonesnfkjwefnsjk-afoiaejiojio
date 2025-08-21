//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define RED_DURATION 10
#define GREEN_DURATION 10
#define YELLOW_DURATION 3

typedef enum { RED, GREEN, YELLOW } TrafficLightState;

typedef struct {
    TrafficLightState state;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
} TrafficLight;

void *traffic_light_controller(void *arg);
void change_light(TrafficLight *light);
const char *state_to_string(TrafficLightState state);

int main() {
    TrafficLight trafficLight;
    trafficLight.state = RED;
    pthread_mutex_init(&trafficLight.mutex, NULL);
    pthread_cond_init(&trafficLight.cond, NULL);

    pthread_t controller_thread;
    pthread_create(&controller_thread, NULL, traffic_light_controller, (void *)&trafficLight);

    while (1) {
        pthread_mutex_lock(&trafficLight.mutex);
        printf("Current State: %s\n", state_to_string(trafficLight.state));
        pthread_mutex_unlock(&trafficLight.mutex);
        sleep(1);
    }

    pthread_join(controller_thread, NULL);
    pthread_mutex_destroy(&trafficLight.mutex);
    pthread_cond_destroy(&trafficLight.cond);
    return 0;
}

void *traffic_light_controller(void *arg) {
    TrafficLight *light = (TrafficLight *)arg;

    while (1) {
        pthread_mutex_lock(&light->mutex);

        switch (light->state) {
            case RED:
                sleep(RED_DURATION);
                light->state = GREEN;
                break;
            case GREEN:
                sleep(GREEN_DURATION);
                light->state = YELLOW;
                break;
            case YELLOW:
                sleep(YELLOW_DURATION);
                light->state = RED;
                break;
        }

        pthread_cond_signal(&light->cond);
        pthread_mutex_unlock(&light->mutex);
    }

    return NULL;
}

const char *state_to_string(TrafficLightState state) {
    switch (state) {
        case RED: return "RED";
        case GREEN: return "GREEN";
        case YELLOW: return "YELLOW";
        default: return "UNKNOWN";
    }
}