//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

#define RED_DURATION 5
#define YELLOW_DURATION 2
#define GREEN_DURATION 5

typedef struct {
    char *color;
    int duration;
} TrafficLight;

TrafficLight lights[3];
pthread_mutex_t mutex;

void* control_traffic_light(void* arg) {
    TrafficLight* light = (TrafficLight*)arg;

    while (1) {
        pthread_mutex_lock(&mutex);
        printf("%s light is ON\n", light->color);
        pthread_mutex_unlock(&mutex);
        sleep(light->duration);
    }

    return NULL;
}

int main() {
    pthread_t threads[3];
    pthread_mutex_init(&mutex, NULL);

    // Initialize traffic lights
    lights[0].color = "RED";
    lights[0].duration = RED_DURATION;
   
    lights[1].color = "YELLOW";
    lights[1].duration = YELLOW_DURATION;

    lights[2].color = "GREEN";
    lights[2].duration = GREEN_DURATION;

    // Create threads for traffic lights
    pthread_create(&threads[0], NULL, control_traffic_light, (void*)&lights[0]);
    pthread_create(&threads[1], NULL, control_traffic_light, (void*)&lights[1]);
    pthread_create(&threads[2], NULL, control_traffic_light, (void*)&lights[2]);

    // Join threads (in practice, we would need a better approach)
    for (int i = 0; i < 3; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&mutex);
    return 0;
}