//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

#define RED_DURATION 5
#define YELLOW_DURATION 2
#define GREEN_DURATION 5

enum TrafficLightState {
    RED,
    GREEN,
    YELLOW
};

volatile enum TrafficLightState currentLight = RED;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void* trafficLightController(void* arg) {
    while (1) {
        pthread_mutex_lock(&mutex);
        switch (currentLight) {
            case RED:
                printf("Light is RED! Stop!\n");
                pthread_mutex_unlock(&mutex);
                sleep(RED_DURATION);
                pthread_mutex_lock(&mutex);
                currentLight = GREEN;
                break;
            case GREEN:
                printf("Light is GREEN! Go!\n");
                pthread_mutex_unlock(&mutex);
                sleep(GREEN_DURATION);
                pthread_mutex_lock(&mutex);
                currentLight = YELLOW;
                break;
            case YELLOW:
                printf("Light is YELLOW! Caution!\n");
                pthread_mutex_unlock(&mutex);
                sleep(YELLOW_DURATION);
                pthread_mutex_lock(&mutex);
                currentLight = RED;
                break;
        }
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

void* pedestrianController(void* arg) {
    while (1) {
        printf("Pedestrian at the crossing...\n");
        
        sleep(1); // Simulate time until the pedestrian presses the button
        
        pthread_mutex_lock(&mutex);
        if (currentLight == GREEN) {
            printf("Pedestrian cannot cross, it's GREEN!\n");
        } else if (currentLight == YELLOW) {
            printf("Pedestrian cannot cross, it's YELLOW!\n");
        } else {
            printf("Pedestrian can cross, it's RED!\n");
        }
        pthread_mutex_unlock(&mutex);
        
        sleep(2); // Simulate the crossing time
    }
    return NULL;
}

int main() {
    pthread_t trafficThread, pedestrianThread;
    
    // Start the traffic light controller
    if (pthread_create(&trafficThread, NULL, trafficLightController, NULL) != 0) {
        fprintf(stderr, "Error creating traffic light thread\n");
        exit(EXIT_FAILURE);
    }
    
    // Start the pedestrian controller
    if (pthread_create(&pedestrianThread, NULL, pedestrianController, NULL) != 0) {
        fprintf(stderr, "Error creating pedestrian thread\n");
        exit(EXIT_FAILURE);
    }
    
    // Wait for the threads to finish (they won't in this case)
    pthread_join(trafficThread, NULL);
    pthread_join(pedestrianThread, NULL);
    
    return 0;
}