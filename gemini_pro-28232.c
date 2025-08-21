//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

// Traffic light states
#define RED 0
#define YELLOW 1
#define GREEN 2

// Traffic light colors
#define RED_COLOR "\e[31m[RED]\e[0m"
#define YELLOW_COLOR "\e[33m[YELLOW]\e[0m"
#define GREEN_COLOR "\e[32m[GREEN]\e[0m"

// Traffic light duration (in seconds)
#define RED_DURATION 10
#define YELLOW_DURATION 5
#define GREEN_DURATION 15

// Traffic light states
int traffic_light_state = RED;

// Traffic light mutex
pthread_mutex_t traffic_light_mutex = PTHREAD_MUTEX_INITIALIZER;

// Traffic light condition variables
pthread_cond_t traffic_light_red_cv = PTHREAD_COND_INITIALIZER;
pthread_cond_t traffic_light_yellow_cv = PTHREAD_COND_INITIALIZER;
pthread_cond_t traffic_light_green_cv = PTHREAD_COND_INITIALIZER;

// Traffic light threads
pthread_t traffic_light_red_thread;
pthread_t traffic_light_yellow_thread;
pthread_t traffic_light_green_thread;

// Traffic light thread functions
void *traffic_light_red_thread_func(void *arg) {
    while (1) {
        // Acquire the traffic light mutex
        pthread_mutex_lock(&traffic_light_mutex);

        // Wait for the traffic light to turn red
        while (traffic_light_state != RED) {
            pthread_cond_wait(&traffic_light_red_cv, &traffic_light_mutex);
        }

        // Set the traffic light to red
        traffic_light_state = RED;

        // Print the traffic light state
        printf("%s\n", RED_COLOR);

        // Sleep for the red duration
        sleep(RED_DURATION);

        // Signal the traffic light to turn yellow
        pthread_cond_signal(&traffic_light_yellow_cv);

        // Release the traffic light mutex
        pthread_mutex_unlock(&traffic_light_mutex);
    }

    return NULL;
}

void *traffic_light_yellow_thread_func(void *arg) {
    while (1) {
        // Acquire the traffic light mutex
        pthread_mutex_lock(&traffic_light_mutex);

        // Wait for the traffic light to turn yellow
        while (traffic_light_state != YELLOW) {
            pthread_cond_wait(&traffic_light_yellow_cv, &traffic_light_mutex);
        }

        // Set the traffic light to yellow
        traffic_light_state = YELLOW;

        // Print the traffic light state
        printf("%s\n", YELLOW_COLOR);

        // Sleep for the yellow duration
        sleep(YELLOW_DURATION);

        // Signal the traffic light to turn green
        pthread_cond_signal(&traffic_light_green_cv);

        // Release the traffic light mutex
        pthread_mutex_unlock(&traffic_light_mutex);
    }

    return NULL;
}

void *traffic_light_green_thread_func(void *arg) {
    while (1) {
        // Acquire the traffic light mutex
        pthread_mutex_lock(&traffic_light_mutex);

        // Wait for the traffic light to turn green
        while (traffic_light_state != GREEN) {
            pthread_cond_wait(&traffic_light_green_cv, &traffic_light_mutex);
        }

        // Set the traffic light to green
        traffic_light_state = GREEN;

        // Print the traffic light state
        printf("%s\n", GREEN_COLOR);

        // Sleep for the green duration
        sleep(GREEN_DURATION);

        // Signal the traffic light to turn red
        pthread_cond_signal(&traffic_light_red_cv);

        // Release the traffic light mutex
        pthread_mutex_unlock(&traffic_light_mutex);
    }

    return NULL;
}

int main() {
    // Create the traffic light threads
    pthread_create(&traffic_light_red_thread, NULL, traffic_light_red_thread_func, NULL);
    pthread_create(&traffic_light_yellow_thread, NULL, traffic_light_yellow_thread_func, NULL);
    pthread_create(&traffic_light_green_thread, NULL, traffic_light_green_thread_func, NULL);

    // Join the traffic light threads
    pthread_join(traffic_light_red_thread, NULL);
    pthread_join(traffic_light_yellow_thread, NULL);
    pthread_join(traffic_light_green_thread, NULL);

    return 0;
}