//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_LIGHTS 3
#define NUM_STATES 3

enum light_state {
    RED,
    YELLOW,
    GREEN
};

enum light_direction {
    NORTH_SOUTH,
    EAST_WEST
};

struct light {
    enum light_state state;
    enum light_direction direction;
    sem_t lock;
};

struct light lights[NUM_LIGHTS];

void *light_thread(void *arg)
{
    struct light *light = (struct light *)arg;

    while (1) {
        sem_wait(&light->lock);

        switch (light->state) {
            case RED:
                printf("Light %d: RED\n", light->direction);
                light->state = YELLOW;
                break;
            case YELLOW:
                printf("Light %d: YELLOW\n", light->direction);
                light->state = GREEN;
                break;
            case GREEN:
                printf("Light %d: GREEN\n", light->direction);
                light->state = RED;
                break;
        }

        sem_post(&light->lock);

        sleep(1);
    }

    return NULL;
}

int main(void)
{
    int i;

    for (i = 0; i < NUM_LIGHTS; i++) {
        lights[i].state = RED;
        lights[i].direction = i;
        sem_init(&lights[i].lock, 0, 1);
        pthread_t thread;
        pthread_create(&thread, NULL, light_thread, &lights[i]);
    }

    while (1) {
        sleep(1);
    }

    return 0;
}