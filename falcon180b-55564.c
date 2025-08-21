//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define RED 0
#define YELLOW 1
#define GREEN 2
#define PEDESTRIAN_RED 3
#define PEDESTRIAN_GREEN 4

int current_state = RED;
int pedestrian_state = PEDESTRIAN_RED;

void *traffic_light(void *arg) {
    int i = 0;
    while (1) {
        switch(current_state) {
            case RED:
                printf("Red light is on.\n");
                break;
            case YELLOW:
                printf("Yellow light is on.\n");
                break;
            case GREEN:
                printf("Green light is on.\n");
                break;
            default:
                printf("Invalid state.\n");
        }
        sleep(1);
        i++;
        if (i == 10) {
            current_state = (current_state + 1) % 3;
            i = 0;
        }
    }
    return NULL;
}

void *pedestrian_light(void *arg) {
    int i = 0;
    while (1) {
        switch(pedestrian_state) {
            case PEDESTRIAN_RED:
                printf("Pedestrian red light is on.\n");
                break;
            case PEDESTRIAN_GREEN:
                printf("Pedestrian green light is on.\n");
                break;
            default:
                printf("Invalid state.\n");
        }
        sleep(1);
        i++;
        if (i == 10) {
            pedestrian_state = (pedestrian_state + 1) % 2;
            i = 0;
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