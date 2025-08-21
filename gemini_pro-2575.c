//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

#define RED 0
#define YELLOW 1
#define GREEN 2
#define WAIT_TIME 5

typedef struct {
    int id;
    int state;
    int next_state;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
} traffic_light;

traffic_light lights[3];

void *traffic_light_controller(void *arg) {
    traffic_light *light = (traffic_light *)arg;

    while (1) {
        pthread_mutex_lock(&light->mutex);
        while (light->state != light->next_state) {
            pthread_cond_wait(&light->cond, &light->mutex);
        }
        light->state = light->next_state;
        printf("Traffic light %d is now %s\n", light->id, light->state == RED ? "RED" : light->state == YELLOW ? "YELLOW" : "GREEN");
        pthread_mutex_unlock(&light->mutex);

        sleep(WAIT_TIME);
    }

    return NULL;
}

int main() {
    int i;

    for (i = 0; i < 3; i++) {
        lights[i].id = i + 1;
        lights[i].state = RED;
        lights[i].next_state = GREEN;
        pthread_mutex_init(&lights[i].mutex, NULL);
        pthread_cond_init(&lights[i].cond, NULL);
    }

    pthread_t threads[3];

    for (i = 0; i < 3; i++) {
        pthread_create(&threads[i], NULL, traffic_light_controller, &lights[i]);
    }

    for (i = 0; i < 3; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}