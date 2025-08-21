//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <string.h>

#define NUM_LIGHTS 4
#define MAX_BRIGHTNESS 100
#define MIN_BRIGHTNESS 0
#define DELAY 5

typedef struct {
    int id;
    int brightness;
} Light;

Light lights[NUM_LIGHTS];

void *light_control(void *arg) {
    int i;
    for(i = 0; i < NUM_LIGHTS; i++) {
        lights[i].brightness = MIN_BRIGHTNESS;
    }
    while(1) {
        usleep(DELAY * 1000);
        for(i = 0; i < NUM_LIGHTS; i++) {
            lights[i].brightness++;
            if(lights[i].brightness > MAX_BRIGHTNESS) {
                lights[i].brightness = MIN_BRIGHTNESS;
            }
        }
    }
    return NULL;
}

int main() {
    int i;
    pthread_t thread_id[NUM_LIGHTS];
    for(i = 0; i < NUM_LIGHTS; i++) {
        lights[i].id = i;
        pthread_create(&thread_id[i], NULL, light_control, (void *)&lights[i]);
    }
    while(1) {
        usleep(DELAY * 1000);
        for(i = 0; i < NUM_LIGHTS; i++) {
            printf("Light %d brightness: %d\n", lights[i].id, lights[i].brightness);
        }
    }
    return 0;
}