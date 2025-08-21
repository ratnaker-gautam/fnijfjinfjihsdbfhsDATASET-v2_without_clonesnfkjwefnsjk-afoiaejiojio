//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define MAX_LIGHTS 4
#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

// Number of seconds for each light
#define RED_TIME 10
#define YELLOW_TIME 5
#define GREEN_TIME 15

// Mutex for critical section
pthread_mutex_t light_mutex = PTHREAD_MUTEX_INITIALIZER;

// Current state of lights
int lights[MAX_LIGHTS] = {RED_LIGHT, RED_LIGHT, RED_LIGHT, RED_LIGHT};

// Function to change the light
void change_light(int light_num) {
    pthread_mutex_lock(&light_mutex);
    if (lights[light_num] == RED_LIGHT) {
        lights[light_num] = GREEN_LIGHT;
    } else if (lights[light_num] == GREEN_LIGHT) {
        lights[light_num] = YELLOW_LIGHT;
    } else {
        lights[light_num] = RED_LIGHT;
    }
    pthread_mutex_unlock(&light_mutex);
}

// Function to run the lights
void* run_lights(void* arg) {
    int light_num = (int) arg;
    while (1) {
        change_light(light_num);
        sleep(RED_TIME);
    }
    return NULL;
}

int main() {
    pthread_t threads[MAX_LIGHTS];
    int i;

    // Create threads for each light
    for (i = 0; i < MAX_LIGHTS; i++) {
        pthread_create(&threads[i], NULL, run_lights, (void*)i);
    }

    // Wait for threads to finish
    for (i = 0; i < MAX_LIGHTS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}