//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4

#define NORTH_SOUTH_LIGHT 1
#define EAST_WEST_LIGHT 2

#define LIGHT_DURATION 10 // in seconds

#define MAX_THREADS 10

struct LightConfig {
    int type;
    int duration;
    int currentState;
    int nextState;
};

void* lightController(void* arg) {
    struct LightConfig* config = (struct LightConfig*) arg;

    while (1) {
        switch (config->currentState) {
            case RED_LIGHT:
                printf("Light is red\n");
                config->currentState = YELLOW_LIGHT;
                break;
            case YELLOW_LIGHT:
                printf("Light is yellow\n");
                config->currentState = GREEN_LIGHT;
                break;
            case GREEN_LIGHT:
                printf("Light is green\n");
                config->currentState = RED_LIGHT;
                break;
            default:
                break;
        }

        sleep(config->duration);
    }

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    struct LightConfig configs[MAX_THREADS];

    int i;
    for (i = 0; i < MAX_THREADS; i++) {
        configs[i].type = rand() % 3; // 0: north-south, 1: east-west, 2: pedestrian
        configs[i].duration = LIGHT_DURATION;
        configs[i].currentState = rand() % 4; // 0: red, 1: yellow, 2: green, 3: pedestrian
        configs[i].nextState = (configs[i].currentState + 1) % 4;

        pthread_create(&threads[i], NULL, lightController, &configs[i]);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}