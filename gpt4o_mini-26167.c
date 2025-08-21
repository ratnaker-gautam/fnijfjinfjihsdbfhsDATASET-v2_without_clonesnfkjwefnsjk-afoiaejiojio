//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <signal.h>

#define RED_DURATION 5
#define YELLOW_DURATION 2
#define GREEN_DURATION 5

typedef enum {
    RED,
    YELLOW,
    GREEN
} TrafficLightState;

TrafficLightState currentState = RED;
pthread_mutex_t lock;

void* trafficLightController(void* arg) {
    while (1) {
        switch (currentState) {
            case RED:
                pthread_mutex_lock(&lock);
                printf("Traffic light is RED. STOP!\n");
                pthread_mutex_unlock(&lock);
                sleep(RED_DURATION);
                currentState = GREEN;
                break;

            case GREEN:
                pthread_mutex_lock(&lock);
                printf("Traffic light is GREEN. GO!\n");
                pthread_mutex_unlock(&lock);
                sleep(GREEN_DURATION);
                currentState = YELLOW;
                break;

            case YELLOW:
                pthread_mutex_lock(&lock);
                printf("Traffic light is YELLOW. SLOW DOWN!\n");
                pthread_mutex_unlock(&lock);
                sleep(YELLOW_DURATION);
                currentState = RED;
                break;
        }
    }
    return NULL;
}

void handle_signal(int signal) {
    pthread_mutex_lock(&lock);
    if (signal == SIGINT) {
        printf("\nTerminating the traffic light controller...\n");
        pthread_mutex_unlock(&lock);
        exit(0);
    }
    pthread_mutex_unlock(&lock);
}

int main() {
    signal(SIGINT, handle_signal);
    pthread_mutex_init(&lock, NULL);
    
    pthread_t trafficLightThread;
    if (pthread_create(&trafficLightThread, NULL, trafficLightController, NULL) != 0) {
        fprintf(stderr, "Error creating traffic light thread\n");
        return EXIT_FAILURE;
    }
    
    // Join on the traffic light thread (optional, since it's infinite).
    pthread_join(trafficLightThread, NULL);

    pthread_mutex_destroy(&lock);
    return EXIT_SUCCESS;
}