//GPT-4o-mini DATASET v1.0 Category: Traffic Light Controller ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define RED_DURATION 5
#define YELLOW_DURATION 2
#define GREEN_DURATION 5

typedef enum { RED, YELLOW, GREEN } TrafficLightState;

typedef struct {
    int id;
    TrafficLightState state;
    pthread_mutex_t lock;
} TrafficLight;

void* control_traffic_light(void* arg) {
    TrafficLight* light = (TrafficLight*)arg;

    while (1) {
        // Set light to RED
        pthread_mutex_lock(&light->lock);
        light->state = RED;
        printf("Traffic Light %d: RED\n", light->id);
        pthread_mutex_unlock(&light->lock);
        sleep(RED_DURATION);

        // Set light to GREEN
        pthread_mutex_lock(&light->lock);
        light->state = GREEN;
        printf("Traffic Light %d: GREEN\n", light->id);
        pthread_mutex_unlock(&light->lock);
        sleep(GREEN_DURATION);

        // Set light to YELLOW
        pthread_mutex_lock(&light->lock);
        light->state = YELLOW;
        printf("Traffic Light %d: YELLOW\n", light->id);
        pthread_mutex_unlock(&light->lock);
        sleep(YELLOW_DURATION);
    }
    return NULL;
}

void initialize_traffic_light(TrafficLight* light, int id) {
    light->id = id;
    light->state = RED;
    pthread_mutex_init(&light->lock, NULL);
}

int main() {
    const int NUM_LIGHTS = 3;
    TrafficLight lights[NUM_LIGHTS];
    pthread_t threads[NUM_LIGHTS];

    // Initialize traffic lights and create threads
    for (int i = 0; i < NUM_LIGHTS; i++) {
        initialize_traffic_light(&lights[i], i+1);
        pthread_create(&threads[i], NULL, control_traffic_light, &lights[i]);
    }

    // Continuously print light states
    while (1) {
        for (int i = 0; i < NUM_LIGHTS; i++) {
            pthread_mutex_lock(&lights[i].lock);
            switch (lights[i].state) {
                case RED:    printf("Light %d: RED\n", lights[i].id); break;
                case YELLOW: printf("Light %d: YELLOW\n", lights[i].id); break;
                case GREEN:  printf("Light %d: GREEN\n", lights[i].id); break;
            }
            pthread_mutex_unlock(&lights[i].lock);
        }
        printf("\n");
        sleep(1);
    }

    // Cleanup threads (though this loop will never terminate)
    for (int i = 0; i < NUM_LIGHTS; i++) {
        pthread_join(threads[i], NULL);
        pthread_mutex_destroy(&lights[i].lock);
    }

    return 0;
}