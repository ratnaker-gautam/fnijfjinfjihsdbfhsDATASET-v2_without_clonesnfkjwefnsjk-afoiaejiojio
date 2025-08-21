//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>

#define NUM_LIGHTS 4
#define DELAY 1000 // milliseconds

typedef struct {
    bool on;
    int brightness;
} Light;

void *light_thread(void *param);

int main() {
    Light lights[NUM_LIGHTS];
    for (int i = 0; i < NUM_LIGHTS; i++) {
        lights[i].on = false;
        lights[i].brightness = 0;
    }

    pthread_t threads[NUM_LIGHTS];
    for (int i = 0; i < NUM_LIGHTS; i++) {
        pthread_create(&threads[i], NULL, light_thread, &lights[i]);
    }

    for (int i = 0; i < NUM_LIGHTS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}

void *light_thread(void *param) {
    Light *light = param;

    while (true) {
        light->on =!light->on;
        light->brightness += 10;
        if (light->brightness > 100) {
            light->brightness = 0;
        }

        printf("Light %d: ", light->brightness);
        if (light->on) {
            printf("On\n");
        } else {
            printf("Off\n");
        }

        sleep(DELAY / 10);
    }

    return NULL;
}