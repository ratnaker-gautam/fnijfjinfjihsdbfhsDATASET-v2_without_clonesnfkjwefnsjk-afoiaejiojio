//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <signal.h>

#define RED_DURATION 5
#define YELLOW_DURATION 2
#define GREEN_DURATION 5

typedef enum { RED, YELLOW, GREEN } TrafficLightState;

typedef struct {
    TrafficLightState state;
    int duration;
} TrafficLight;

TrafficLight trafficLight;
pthread_mutex_t lock;

void* controlTrafficLight(void* arg);
void changeState(TrafficLightState newState, int duration);
void displayState();
void signalHandler(int sig);

int main() {
    signal(SIGINT, signalHandler);
    
    trafficLight.state = RED;
    trafficLight.duration = RED_DURATION;

    pthread_mutex_init(&lock, NULL);
    
    pthread_t trafficLightThread;
    pthread_create(&trafficLightThread, NULL, controlTrafficLight, NULL);

    pthread_join(trafficLightThread, NULL);
    pthread_mutex_destroy(&lock);

    return 0;
}

void* controlTrafficLight(void* arg) {
    while (1) {
        pthread_mutex_lock(&lock);
        displayState();
        sleep(trafficLight.duration);

        if (trafficLight.state == RED) {
            changeState(GREEN, GREEN_DURATION);
        } else if (trafficLight.state == GREEN) {
            changeState(YELLOW, YELLOW_DURATION);
        } else if (trafficLight.state == YELLOW) {
            changeState(RED, RED_DURATION);
        }

        pthread_mutex_unlock(&lock);
    }
}

void changeState(TrafficLightState newState, int duration) {
    trafficLight.state = newState;
    trafficLight.duration = duration;
}

void displayState() {
    switch (trafficLight.state) {
        case RED:
            printf("Traffic Light is RED. Duration: %d seconds\n", trafficLight.duration);
            break;
        case YELLOW:
            printf("Traffic Light is YELLOW. Duration: %d seconds\n", trafficLight.duration);
            break;
        case GREEN:
            printf("Traffic Light is GREEN. Duration: %d seconds\n", trafficLight.duration);
            break;
    }
}

void signalHandler(int sig) {
    if (sig == SIGINT) {
        printf("\nTraffic Light System shutting down...\n");
        exit(0);
    }
}