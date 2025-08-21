//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: paranoid
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdbool.h>

#define GREEN_DURATION 10
#define YELLOW_DURATION 2
#define RED_DURATION 10

typedef enum { RED, YELLOW, GREEN } LightState;

typedef struct {
    LightState state;
    pthread_mutex_t lock;
    sem_t semaphore;
} TrafficLight;

TrafficLight trafficLight;

void* light_controller(void* arg) {
    while (true) {
        pthread_mutex_lock(&trafficLight.lock);
        
        // Switch to GREEN
        trafficLight.state = GREEN;
        printf("Traffic Light is GREEN! You can go! (Duration: %d seconds)\n", GREEN_DURATION);
        pthread_mutex_unlock(&trafficLight.lock);
        sem_post(&trafficLight.semaphore);
        sleep(GREEN_DURATION);

        pthread_mutex_lock(&trafficLight.lock);
        
        // Switch to YELLOW
        trafficLight.state = YELLOW;
        printf("Traffic Light is YELLOW! Prepare to stop! (Duration: %d seconds)\n", YELLOW_DURATION);
        pthread_mutex_unlock(&trafficLight.lock);
        sem_post(&trafficLight.semaphore);
        sleep(YELLOW_DURATION);

        pthread_mutex_lock(&trafficLight.lock);
        
        // Switch to RED
        trafficLight.state = RED;
        printf("Traffic Light is RED! You must stop! (Duration: %d seconds)\n", RED_DURATION);
        pthread_mutex_unlock(&trafficLight.lock);
        sem_post(&trafficLight.semaphore);
        sleep(RED_DURATION);
    }
}

void* road_user(void* arg) {
    while (true) {
        sem_wait(&trafficLight.semaphore);
        pthread_mutex_lock(&trafficLight.lock);

        if (trafficLight.state == RED) {
            printf("Road user is waiting... (Light is RED)\n");
        } else if (trafficLight.state == YELLOW) {
            printf("Road user is preparing to stop... (Light is YELLOW)\n");
        } else {
            printf("Road user is passing through... (Light is GREEN)\n");
        }

        pthread_mutex_unlock(&trafficLight.lock);
        usleep(500000); // Check every 0.5 seconds
    }
}

int main() {
    pthread_t controller_thread, user_thread;

    // Initialize traffic light state and synchronization tools
    trafficLight.state = RED;
    pthread_mutex_init(&trafficLight.lock, NULL);
    sem_init(&trafficLight.semaphore, 0, 0);

    // Create the traffic light controller thread
    if (pthread_create(&controller_thread, NULL, light_controller, NULL) != 0) {
        fprintf(stderr, "Error creating traffic light controller thread.\n");
        return EXIT_FAILURE;
    }

    // Create a thread for road users
    if (pthread_create(&user_thread, NULL, road_user, NULL) != 0) {
        fprintf(stderr, "Error creating road user thread.\n");
        return EXIT_FAILURE;
    }

    // Wait for the traffic light controller to finish (it won't, in this example)
    pthread_join(controller_thread, NULL);
    pthread_join(user_thread, NULL);

    // Clean up resources
    pthread_mutex_destroy(&trafficLight.lock);
    sem_destroy(&trafficLight.semaphore);
    
    return EXIT_SUCCESS;
}