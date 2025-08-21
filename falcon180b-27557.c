//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4

#define RED_LIGHT_DURATION 20
#define YELLOW_LIGHT_DURATION 5
#define GREEN_LIGHT_DURATION 30
#define PEDESTRIAN_LIGHT_DURATION 10

int current_light = RED_LIGHT;
int light_duration = RED_LIGHT_DURATION;
int pedestrian_light_duration = PEDESTRIAN_LIGHT_DURATION;

void *traffic_light_controller(void *arg) {
    while (1) {
        switch (current_light) {
            case RED_LIGHT:
                printf("Red light on.\n");
                light_duration = RED_LIGHT_DURATION;
                current_light = GREEN_LIGHT;
                break;
            case YELLOW_LIGHT:
                printf("Yellow light on.\n");
                light_duration = YELLOW_LIGHT_DURATION;
                current_light = GREEN_LIGHT;
                break;
            case GREEN_LIGHT:
                printf("Green light on.\n");
                light_duration = GREEN_LIGHT_DURATION;
                current_light = RED_LIGHT;
                break;
            case PEDESTRIAN_LIGHT:
                printf("Pedestrian light on.\n");
                light_duration = PEDESTRIAN_LIGHT_DURATION;
                current_light = GREEN_LIGHT;
                break;
        }
        sleep(light_duration);
    }
    return NULL;
}

int main() {
    pthread_t traffic_light_thread;
    int ret;

    ret = pthread_create(&traffic_light_thread, NULL, traffic_light_controller, NULL);
    if (ret!= 0) {
        printf("Error creating thread.\n");
        exit(1);
    }

    while (1) {
        switch (current_light) {
            case RED_LIGHT:
                printf("Red light on.\n");
                break;
            case YELLOW_LIGHT:
                printf("Yellow light on.\n");
                break;
            case GREEN_LIGHT:
                printf("Green light on.\n");
                break;
            case PEDESTRIAN_LIGHT:
                printf("Pedestrian light on.\n");
                break;
        }
        sleep(1);
    }

    return 0;
}