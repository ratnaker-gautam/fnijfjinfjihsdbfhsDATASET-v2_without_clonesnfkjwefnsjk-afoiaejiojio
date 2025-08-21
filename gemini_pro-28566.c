//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <signal.h>
#include <pthread.h>

#define NUM_LIGHTS 3
#define RED 0
#define YELLOW 1
#define GREEN 2

struct traffic_light {
    int color;
    pthread_mutex_t lock;
    pthread_cond_t cond;
};

struct traffic_light lights[NUM_LIGHTS];

void *traffic_light_controller(void *arg) {
    int i, next_color;

    while (1) {
        for (i = 0; i < NUM_LIGHTS; i++) {
            pthread_mutex_lock(&lights[i].lock);

            // Wait for the current light to turn red
            while (lights[i].color != RED) {
                pthread_cond_wait(&lights[i].cond, &lights[i].lock);
            }

            // Change the next light to green
            next_color = (i + 1) % NUM_LIGHTS;
            lights[next_color].color = GREEN;

            // Signal the next light to turn green
            pthread_cond_signal(&lights[next_color].cond);

            // Unlock the current light
            pthread_mutex_unlock(&lights[i].lock);
        }
    }

    return NULL;
}

int main() {
    int i;

    // Initialize the traffic lights
    for (i = 0; i < NUM_LIGHTS; i++) {
        lights[i].color = RED;
        pthread_mutex_init(&lights[i].lock, NULL);
        pthread_cond_init(&lights[i].cond, NULL);
    }

    // Start the traffic light controller thread
    pthread_t tid;
    pthread_create(&tid, NULL, traffic_light_controller, NULL);

    // Wait for the user to press Ctrl-C
    while (1) {
        sleep(1);
    }

    // Clean up
    for (i = 0; i < NUM_LIGHTS; i++) {
        pthread_mutex_destroy(&lights[i].lock);
        pthread_cond_destroy(&lights[i].cond);
    }

    return 0;
}