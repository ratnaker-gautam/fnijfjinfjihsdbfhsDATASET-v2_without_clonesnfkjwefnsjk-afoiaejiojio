//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>
#include <pthread.h>

#define RED_DURATION 10
#define GREEN_DURATION 10
#define YELLOW_DURATION 3

typedef struct TrafficLight {
    char *color;
    int duration;
} TrafficLight;

typedef struct TrafficController {
    TrafficLight *lights;
    int currentLightIndex;
    pthread_mutex_t lock;
    int running;
} TrafficController;

void *traffic_light_cycle(void *arg) {
    TrafficController *controller = (TrafficController *)arg;
    while (controller->running) {
        pthread_mutex_lock(&controller->lock);
        
        TrafficLight *currentLight = &controller->lights[controller->currentLightIndex];
        printf("Current Light: %s\n", currentLight->color);
        fflush(stdout);

        sleep(currentLight->duration);
        
        // Move to the next light
        controller->currentLightIndex = (controller->currentLightIndex + 1) % 3;
        
        pthread_mutex_unlock(&controller->lock);
    }
    return NULL;
}

void signal_handler(int signum) {
    printf("\nTraffic Controller shutting down...\n");
    exit(0);
}

int main() {
    signal(SIGINT, signal_handler);

    TrafficLight lights[] = {
        {"RED", RED_DURATION},
        {"GREEN", GREEN_DURATION},
        {"YELLOW", YELLOW_DURATION}
    };

    TrafficController controller;
    controller.lights = lights;
    controller.currentLightIndex = 0;
    controller.running = 1;
    pthread_mutex_init(&controller.lock, NULL);

    pthread_t thread_id;
    if (pthread_create(&thread_id, NULL, traffic_light_cycle, (void *)&controller) != 0) {
        fprintf(stderr, "Error creating thread.\n");
        return 1;
    }

    printf("Traffic Light Controller started. Press Ctrl+C to stop.\n");

    pthread_join(thread_id, NULL);  // Wait for the light cycle thread to finish

    controller.running = 0;
    pthread_mutex_destroy(&controller.lock);

    return 0;
}