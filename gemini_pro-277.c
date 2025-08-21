//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdbool.h>
#include <stdatomic.h>

#define N_ROADS 4
#define ROAD_LENGTH 5

typedef enum { RED, GREEN, AMBER } light_state;

typedef struct {
    pthread_t thread;
    sem_t mutex;
    atomic_bool should_run;
    light_state state;
    char *name;
} traffic_light;

// Shared memory
volatile bool should_terminate = false;
traffic_light lights[N_ROADS];

void *traffic_light_thread(void *arg) {
    traffic_light *light = (traffic_light *)arg;

    while (light->should_run) {
        sem_wait(&light->mutex);
        switch (light->state) {
        case RED:
            light->state = GREEN;
            printf("%s: GREEN\n", light->name);
            sleep(1);
            break;
        case GREEN:
            light->state = AMBER;
            printf("%s: AMBER\n", light->name);
            sleep(1);
            break;
        case AMBER:
            light->state = RED;
            printf("%s: RED\n", light->name);
            sleep(1);
            break;
        }
        sem_post(&light->mutex);
    }

    pthread_exit(NULL);
}

void init_traffic_lights() {
    for (int i = 0; i < N_ROADS; i++) {
        lights[i].should_run = true;
        sem_init(&lights[i].mutex, 0, 1);
        lights[i].state = RED;
        asprintf(&lights[i].name, "Road %d", i + 1);

        if (pthread_create(&lights[i].thread, NULL, traffic_light_thread, &lights[i]) != 0) {
            perror("pthread_create");
            exit(EXIT_FAILURE);
        }
    }
}

void destroy_traffic_lights() {
    for (int i = 0; i < N_ROADS; i++) {
        lights[i].should_run = false;
        sem_destroy(&lights[i].mutex);
        pthread_join(lights[i].thread, NULL);
        free(lights[i].name);
    }
}

int main() {
    init_traffic_lights();

    // Main loop
    while (!should_terminate) {
        // Check for user input
        char c = getchar();
        if (c == 'q' || c == 'Q') {
            should_terminate = true;
        }
    }

    destroy_traffic_lights();
    return 0;
}