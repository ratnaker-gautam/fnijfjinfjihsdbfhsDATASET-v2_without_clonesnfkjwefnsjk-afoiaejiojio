//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

// Define the traffic light states
enum state { RED, GREEN, YELLOW };

// Define the traffic light colors
enum color { OFF, RED_LIGHT, YELLOW_LIGHT, GREEN_LIGHT };

// Define the traffic light directions
enum direction { NORTH, SOUTH, EAST, WEST };

// Create a mutex to protect the shared variables
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Create a condition variable to wait for the traffic light to change
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Create the traffic light state variables
enum state north_state = RED;
enum state south_state = RED;
enum state east_state = RED;
enum state west_state = RED;

// Create the traffic light color variables
enum color north_color = OFF;
enum color south_color = OFF;
enum color east_color = OFF;
enum color west_color = OFF;

// Create the traffic light direction variables
enum direction north_direction = NORTH;
enum direction south_direction = SOUTH;
enum direction east_direction = EAST;
enum direction west_direction = WEST;

// Create the traffic light control thread
void *traffic_light_controller(void *arg) {
    while (1) {
        // Lock the mutex
        pthread_mutex_lock(&mutex);

        // Wait for the traffic light to change
        pthread_cond_wait(&cond, &mutex);

        // Update the traffic light state
        switch (north_state) {
            case RED:
                north_state = GREEN;
                north_color = GREEN_LIGHT;
                break;
            case GREEN:
                north_state = YELLOW;
                north_color = YELLOW_LIGHT;
                break;
            case YELLOW:
                north_state = RED;
                north_color = OFF;
                break;
        }

        switch (south_state) {
            case RED:
                south_state = GREEN;
                south_color = GREEN_LIGHT;
                break;
            case GREEN:
                south_state = YELLOW;
                south_color = YELLOW_LIGHT;
                break;
            case YELLOW:
                south_state = RED;
                south_color = OFF;
                break;
        }

        switch (east_state) {
            case RED:
                east_state = GREEN;
                east_color = GREEN_LIGHT;
                break;
            case GREEN:
                east_state = YELLOW;
                east_color = YELLOW_LIGHT;
                break;
            case YELLOW:
                east_state = RED;
                east_color = OFF;
                break;
        }

        switch (west_state) {
            case RED:
                west_state = GREEN;
                west_color = GREEN_LIGHT;
                break;
            case GREEN:
                west_state = YELLOW;
                west_color = YELLOW_LIGHT;
                break;
            case YELLOW:
                west_state = RED;
                west_color = OFF;
                break;
        }

        // Unlock the mutex
        pthread_mutex_unlock(&mutex);

        // Sleep for 1 second
        sleep(1);
    }

    return NULL;
}

// Create the traffic light request thread
void *traffic_light_request(void *arg) {
    while (1) {
        // Lock the mutex
        pthread_mutex_lock(&mutex);

        // Request the traffic light to change
        switch (*((enum direction *)arg)) {
            case NORTH:
                north_state = GREEN;
                break;
            case SOUTH:
                south_state = GREEN;
                break;
            case EAST:
                east_state = GREEN;
                break;
            case WEST:
                west_state = GREEN;
                break;
        }

        // Signal the condition variable
        pthread_cond_signal(&cond);

        // Unlock the mutex
        pthread_mutex_unlock(&mutex);

        // Sleep for 5 seconds
        sleep(5);
    }

    return NULL;
}

// Create the main function
int main(int argc, char **argv) {
    // Create the traffic light control thread
    pthread_t traffic_light_controller_thread;
    pthread_create(&traffic_light_controller_thread, NULL, traffic_light_controller, NULL);

    // Create the traffic light request thread
    pthread_t traffic_light_request_thread;
    pthread_create(&traffic_light_request_thread, NULL, traffic_light_request, &north_direction);

    // Join the threads
    pthread_join(traffic_light_controller_thread, NULL);
    pthread_join(traffic_light_request_thread, NULL);

    return 0;
}