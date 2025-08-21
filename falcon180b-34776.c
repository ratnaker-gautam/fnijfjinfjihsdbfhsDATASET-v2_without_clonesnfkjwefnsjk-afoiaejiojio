//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 3
#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2
#define LIGHT_DELAY 5

pthread_t thread_id[NUM_THREADS];

void *traffic_light(void *arg) {
    int *light_state = arg;

    while (1) {
        switch (*light_state) {
            case RED_LIGHT:
                printf("Red light is on\n");
                break;
            case YELLOW_LIGHT:
                printf("Yellow light is on\n");
                break;
            case GREEN_LIGHT:
                printf("Green light is on\n");
                break;
            default:
                printf("Invalid light state\n");
                break;
        }
        sleep(LIGHT_DELAY);
        (*light_state)++;
        if (*light_state > GREEN_LIGHT) {
            *light_state = RED_LIGHT;
        }
    }
}

int main() {
    int light_state = RED_LIGHT;

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&thread_id[i], NULL, traffic_light, &light_state);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(thread_id[i], NULL);
    }

    return 0;
}