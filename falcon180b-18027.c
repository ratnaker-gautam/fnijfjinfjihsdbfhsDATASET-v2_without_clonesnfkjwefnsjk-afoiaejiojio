//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <pthread.h>

#define RED 1
#define GREEN 2
#define YELLOW 3
#define PEDESTRIAN 4
#define RED_PEDESTRIAN 5
#define YELLOW_PEDESTRIAN 6
#define GREEN_PEDESTRIAN 7

int state = RED;
int pedestrian_state = RED_PEDESTRIAN;

void *traffic_light(void *arg) {
    while (1) {
        if (state == RED) {
            printf("Traffic light is red\n");
            sleep(10);
            state = GREEN;
        } else if (state == GREEN) {
            printf("Traffic light is green\n");
            sleep(20);
            state = YELLOW;
        } else if (state == YELLOW) {
            printf("Traffic light is yellow\n");
            sleep(5);
            state = RED;
        }
    }
    return NULL;
}

void *pedestrian_light(void *arg) {
    while (1) {
        if (pedestrian_state == RED_PEDESTRIAN) {
            printf("Pedestrian light is red\n");
            sleep(10);
            pedestrian_state = GREEN_PEDESTRIAN;
        } else if (pedestrian_state == GREEN_PEDESTRIAN) {
            printf("Pedestrian light is green\n");
            sleep(20);
            pedestrian_state = YELLOW_PEDESTRIAN;
        } else if (pedestrian_state == YELLOW_PEDESTRIAN) {
            printf("Pedestrian light is yellow\n");
            sleep(5);
            pedestrian_state = RED_PEDESTRIAN;
        }
    }
    return NULL;
}

int main() {
    pthread_t traffic_thread, pedestrian_thread;

    pthread_create(&traffic_thread, NULL, traffic_light, NULL);
    pthread_create(&pedestrian_thread, NULL, pedestrian_light, NULL);

    pthread_join(traffic_thread, NULL);
    pthread_join(pedestrian_thread, NULL);

    return 0;
}