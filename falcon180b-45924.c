//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define RED 0
#define YELLOW 1
#define GREEN 2

#define LIGHT_DELAY 3
#define PEDESTRIAN_DELAY 5

int light_state = RED;
int pedestrian_light_state = RED;

void *traffic_light(void *arg) {
    while (1) {
        if (light_state == RED) {
            printf("Traffic Light: RED\n");
            fflush(stdout);
            sleep(LIGHT_DELAY);
            light_state = GREEN;
        } else if (light_state == GREEN) {
            printf("Traffic Light: GREEN\n");
            fflush(stdout);
            sleep(LIGHT_DELAY);
            light_state = YELLOW;
        } else if (light_state == YELLOW) {
            printf("Traffic Light: YELLOW\n");
            fflush(stdout);
            sleep(LIGHT_DELAY);
            light_state = RED;
        }
    }
    return NULL;
}

void *pedestrian_light(void *arg) {
    while (1) {
        if (pedestrian_light_state == RED) {
            printf("Pedestrian Light: RED\n");
            fflush(stdout);
            sleep(PEDESTRIAN_DELAY);
            pedestrian_light_state = GREEN;
        } else if (pedestrian_light_state == GREEN) {
            printf("Pedestrian Light: GREEN\n");
            fflush(stdout);
            sleep(PEDESTRIAN_DELAY);
            pedestrian_light_state = YELLOW;
        } else if (pedestrian_light_state == YELLOW) {
            printf("Pedestrian Light: YELLOW\n");
            fflush(stdout);
            sleep(PEDESTRIAN_DELAY);
            pedestrian_light_state = RED;
        }
    }
    return NULL;
}

int main() {
    pthread_t traffic_light_thread, pedestrian_light_thread;
    int ret;

    ret = pthread_create(&traffic_light_thread, NULL, traffic_light, NULL);
    if (ret!= 0) {
        printf("Error creating traffic light thread\n");
        exit(1);
    }

    ret = pthread_create(&pedestrian_light_thread, NULL, pedestrian_light, NULL);
    if (ret!= 0) {
        printf("Error creating pedestrian light thread\n");
        exit(1);
    }

    while (1) {
        sleep(1);
    }

    return 0;
}