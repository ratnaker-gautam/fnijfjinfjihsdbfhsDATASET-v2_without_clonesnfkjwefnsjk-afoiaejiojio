//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <pthread.h>

#define RED_DURATION     10  // Duration for Red light
#define YELLOW_DURATION  3   // Duration for Yellow light
#define GREEN_DURATION   7   // Duration for Green light

typedef enum {
    RED,
    YELLOW,
    GREEN
} TrafficLightState;

pthread_mutex_t mutex;
TrafficLightState current_state = RED;
int running = 1;

void* traffic_light_controller(void* arg) {
    while (running) {
        pthread_mutex_lock(&mutex);
        switch (current_state) {
            case RED:
                printf("\033[31mRED light ON\033[0m\n");
                sleep(RED_DURATION);
                current_state = GREEN;
                break;
            case GREEN:
                printf("\033[32mGREEN light ON\033[0m\n");
                sleep(GREEN_DURATION);
                current_state = YELLOW;
                break;
            case YELLOW:
                printf("\033[33mYELLOW light ON\033[0m\n");
                sleep(YELLOW_DURATION);
                current_state = RED;
                break;
        }
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

void signal_handler(int signum) {
    if (signum == SIGINT) {
        printf("\nStopping traffic light controller...\n");
        running = 0;
    }
}

int main() {
    pthread_t light_thread;

    pthread_mutex_init(&mutex, NULL);
    signal(SIGINT, signal_handler);

    if (pthread_create(&light_thread, NULL, traffic_light_controller, NULL)) {
        fprintf(stderr, "Error creating thread\n");
        return 1;
    }

    printf("Traffic Light Controller - Press Ctrl+C to stop\n");
    pthread_join(light_thread, NULL);

    pthread_mutex_destroy(&mutex);
    printf("Traffic Light Controller stopped.\n");
    return 0;
}