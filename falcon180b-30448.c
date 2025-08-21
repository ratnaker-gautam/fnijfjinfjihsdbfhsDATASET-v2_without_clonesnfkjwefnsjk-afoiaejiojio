//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define RED_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 5
#define GREEN_LIGHT_DURATION 20
#define TOTAL_CYCLE_DURATION (RED_LIGHT_DURATION + YELLOW_LIGHT_DURATION + GREEN_LIGHT_DURATION)
#define NUM_CYCLES 10

typedef enum {
    RED_LIGHT,
    YELLOW_LIGHT,
    GREEN_LIGHT
} LightColor;

void *traffic_light_controller(void *arg) {
    int i;
    LightColor light_color = RED_LIGHT;

    for (i = 0; i < NUM_CYCLES; i++) {
        printf("Current light: %s\n", light_color == RED_LIGHT? "RED" : light_color == YELLOW_LIGHT? "YELLOW" : "GREEN");
        fflush(stdout);

        if (light_color == RED_LIGHT) {
            light_color = YELLOW_LIGHT;
        } else if (light_color == YELLOW_LIGHT) {
            light_color = GREEN_LIGHT;
        } else {
            light_color = RED_LIGHT;
        }

        sleep(TOTAL_CYCLE_DURATION / NUM_CYCLES);
    }

    return NULL;
}

int main() {
    pthread_t thread_id;
    int ret;

    ret = pthread_create(&thread_id, NULL, traffic_light_controller, NULL);
    if (ret!= 0) {
        fprintf(stderr, "Error creating thread: %d\n", ret);
        exit(EXIT_FAILURE);
    }

    pthread_join(thread_id, NULL);

    return 0;
}