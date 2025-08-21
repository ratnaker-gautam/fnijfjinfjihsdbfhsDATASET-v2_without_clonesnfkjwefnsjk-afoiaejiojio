//Falcon2-11B DATASET v1.0 Category: Traffic Light Controller ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>
#include <pthread.h>

// Global variables
pthread_mutex_t mutex;
bool red_light = false;
bool yellow_light = false;
bool green_light = false;

void set_lights(bool r, bool y, bool g) {
    pthread_mutex_lock(&mutex);
    red_light = r;
    yellow_light = y;
    green_light = g;
    pthread_mutex_unlock(&mutex);
}

void* light_controller(void* arg) {
    // Check if the argument is valid
    if (arg!= NULL) {
        printf("Invalid argument provided\n");
        return NULL;
    }
    
    // Set the initial lights
    set_lights(false, false, false);
    
    // Enter a loop to control the lights
    while (true) {
        // Lock the mutex to prevent race conditions
        pthread_mutex_lock(&mutex);
        
        // Check if the red light should be on
        if (red_light == true) {
            set_lights(false, false, true);
            pthread_mutex_unlock(&mutex);
            usleep(200000);
            set_lights(false, true, false);
            pthread_mutex_unlock(&mutex);
            usleep(500000);
            set_lights(true, false, false);
            pthread_mutex_unlock(&mutex);
        }
        
        // Check if the yellow light should be on
        if (yellow_light == true) {
            set_lights(false, true, false);
            pthread_mutex_unlock(&mutex);
            usleep(500000);
            set_lights(false, false, true);
            pthread_mutex_unlock(&mutex);
            usleep(200000);
            set_lights(false, false, false);
            pthread_mutex_unlock(&mutex);
        }
        
        // Check if the green light should be on
        if (green_light == true) {
            set_lights(false, false, true);
            pthread_mutex_unlock(&mutex);
            usleep(200000);
            set_lights(true, false, false);
            pthread_mutex_unlock(&mutex);
            usleep(500000);
            set_lights(false, false, false);
            pthread_mutex_unlock(&mutex);
        }
        
        // Unlock the mutex
        pthread_mutex_unlock(&mutex);
    }
    
    return NULL;
}

int main() {
    pthread_t thread;
    
    // Create the mutex
    pthread_mutex_init(&mutex, NULL);
    
    // Create the thread
    pthread_create(&thread, NULL, light_controller, NULL);
    
    // Wait for the thread to finish
    pthread_join(thread, NULL);
    
    // Free the mutex
    pthread_mutex_destroy(&mutex);
    
    return 0;
}