//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <signal.h>

#define RED_DURATION 10
#define GREEN_DURATION 7
#define YELLOW_DURATION 3

volatile sig_atomic_t stop_program = 0;

typedef enum {
    RED,
    GREEN,
    YELLOW
} TrafficLightState;

typedef struct {
    TrafficLightState current_state;
    pthread_mutex_t lock;
    pthread_cond_t condition;
} TrafficLight;

void* traffic_light_controller(void* arg) {
    TrafficLight* light = (TrafficLight*)arg;

    while (!stop_program) {
        // Red light
        pthread_mutex_lock(&light->lock);
        light->current_state = RED;
        printf("Traffic Light: RED\n");
        pthread_cond_broadcast(&light->condition);
        pthread_mutex_unlock(&light->lock);
        sleep(RED_DURATION);

        // Green light
        pthread_mutex_lock(&light->lock);
        light->current_state = GREEN;
        printf("Traffic Light: GREEN\n");
        pthread_cond_broadcast(&light->condition);
        pthread_mutex_unlock(&light->lock);
        sleep(GREEN_DURATION);

        // Yellow light
        pthread_mutex_lock(&light->lock);
        light->current_state = YELLOW;
        printf("Traffic Light: YELLOW\n");
        pthread_cond_broadcast(&light->condition);
        pthread_mutex_unlock(&light->lock);
        sleep(YELLOW_DURATION);
    }

    return NULL;
}

void signal_handler(int signum) {
    stop_program = 1;
}

int main() {
    signal(SIGINT, signal_handler);

    TrafficLight traffic_light;
    traffic_light.current_state = RED;

    pthread_mutex_init(&traffic_light.lock, NULL);
    pthread_cond_init(&traffic_light.condition, NULL);

    pthread_t controller_thread;
    pthread_create(&controller_thread, NULL, traffic_light_controller, (void*)&traffic_light);

    while (!stop_program) {
        pthread_mutex_lock(&traffic_light.lock);
        while (!stop_program) {
            pthread_cond_wait(&traffic_light.condition, &traffic_light.lock);
            switch (traffic_light.current_state) {
                case RED:
                    fprintf(stdout, "WAIT - RED LIGHT\n");
                    break;
                case GREEN:
                    fprintf(stdout, "GO - GREEN LIGHT\n");
                    break;
                case YELLOW:
                    fprintf(stdout, "PREPARE TO STOP - YELLOW LIGHT\n");
                    break;
            }
            fflush(stdout);
        }
        pthread_mutex_unlock(&traffic_light.lock);
    }

    pthread_join(controller_thread, NULL);
    pthread_mutex_destroy(&traffic_light.lock);
    pthread_cond_destroy(&traffic_light.condition);

    printf("Traffic Light Controller terminated gracefully.\n");
    return 0;
}