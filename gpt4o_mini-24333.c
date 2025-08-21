//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <signal.h>

#define GREEN_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 2
#define RED_LIGHT_DURATION 10

typedef enum {
    RED,
    YELLOW,
    GREEN
} TrafficLightState;

TrafficLightState current_light = RED;
pthread_mutex_t light_mutex;
int running = 1;

void *traffic_light_controller(void *arg) {
    while (running) {
        // Green light
        pthread_mutex_lock(&light_mutex);
        current_light = GREEN;
        printf("Traffic Light: GREEN\n");
        pthread_mutex_unlock(&light_mutex);
        sleep(GREEN_LIGHT_DURATION);
        
        // Yellow light
        pthread_mutex_lock(&light_mutex);
        current_light = YELLOW;
        printf("Traffic Light: YELLOW\n");
        pthread_mutex_unlock(&light_mutex);
        sleep(YELLOW_LIGHT_DURATION);
        
        // Red light
        pthread_mutex_lock(&light_mutex);
        current_light = RED;
        printf("Traffic Light: RED\n");
        pthread_mutex_unlock(&light_mutex);
        sleep(RED_LIGHT_DURATION);
    }
    return NULL;
}

void *car_arrival(void *arg) {
    int car_id = *((int *)arg);
    while (running) {
        pthread_mutex_lock(&light_mutex);
        if (current_light == RED) {
            printf("Car %d is waiting at the RED light.\n", car_id);
        } else if (current_light == GREEN) {
            printf("Car %d is passing through the GREEN light!\n", car_id);
        }
        pthread_mutex_unlock(&light_mutex);
        sleep(rand() % 5 + 1); // Simulate random time until next car arrival
    }
    return NULL;
}

void signal_handler(int signum) {
    running = 0;
}

int main() {
    signal(SIGINT, signal_handler);
    pthread_t traffic_light_thread, car_threads[5];
    int car_ids[5];

    pthread_mutex_init(&light_mutex, NULL);
    
    // Start the traffic light controller thread
    pthread_create(&traffic_light_thread, NULL, traffic_light_controller, NULL);

    // Start car arrival threads
    for (int i = 0; i < 5; i++) {
        car_ids[i] = i + 1; // Car IDs from 1 to 5
        pthread_create(&car_threads[i], NULL, car_arrival, &car_ids[i]);
    }

    // Wait for the traffic light thread to finish
    pthread_join(traffic_light_thread, NULL);

    // Wait for car threads to finish
    for (int i = 0; i < 5; i++) {
        pthread_join(car_threads[i], NULL);
    }

    pthread_mutex_destroy(&light_mutex);
    printf("Traffic Light Controller has stopped.\n");
    return 0;
}