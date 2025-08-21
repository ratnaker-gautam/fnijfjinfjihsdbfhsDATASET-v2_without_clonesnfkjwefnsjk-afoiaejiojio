//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <signal.h>

#define RED_DURATION 10
#define GREEN_DURATION 10
#define YELLOW_DURATION 3

typedef enum {
    RED,
    GREEN,
    YELLOW
} TrafficLightState;

TrafficLightState current_state;
pthread_mutex_t lock;

void* traffic_light_control(void* arg) {
    while (1) {
        pthread_mutex_lock(&lock);
        
        // RED LIGHT
        current_state = RED;
        printf("\033[31mRED LIGHT - STOP\033[0m\n");
        fflush(stdout); // Flush output buffer to update immediately
        sleep(RED_DURATION);

        // GREEN LIGHT
        current_state = GREEN;
        printf("\033[32mGREEN LIGHT - GO\033[0m\n");
        fflush(stdout);
        sleep(GREEN_DURATION);
        
        // YELLOW LIGHT
        current_state = YELLOW;
        printf("\033[33mYELLOW LIGHT - CAUTION\033[0m\n");
        fflush(stdout);
        sleep(YELLOW_DURATION);
        
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

void signal_handler(int signo) {
    if (signo == SIGINT) {
        pthread_mutex_unlock(&lock);
        printf("\nTraffic light system stopped safely.\n");
        exit(0);
    }
}

void display_traffic_light_state() {
    while (1) {
        pthread_mutex_lock(&lock);
        switch (current_state) {
            case RED:
                printf("\033[41mCurrent State: RED\033[0m\n");
                break;
            case GREEN:
                printf("\033[42mCurrent State: GREEN\033[0m\n");
                break;
            case YELLOW:
                printf("\033[43mCurrent State: YELLOW\033[0m\n");
                break;
        }
        pthread_mutex_unlock(&lock);
        sleep(1);  // Update every second
    }
}

int main() {
    // Initialize the traffic light system
    signal(SIGINT, signal_handler);
    pthread_t traffic_light_thread, display_thread;
    current_state = RED;

    // Initialize mutex
    if (pthread_mutex_init(&lock, NULL) != 0) {
        printf("Mutex init failed.\n");
        return 1;
    }

    // Create threads
    pthread_create(&traffic_light_thread, NULL, traffic_light_control, NULL);
    pthread_create(&display_thread, NULL, display_traffic_light_state, NULL);

    // Wait for threads to finish
    pthread_join(traffic_light_thread, NULL);
    pthread_join(display_thread, NULL);

    pthread_mutex_destroy(&lock);
    return 0;
}