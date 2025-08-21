//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define GREEN 1
#define YELLOW 2
#define RED 3
#define PEDESTRIAN_GREEN 4
#define PEDESTRIAN_RED 5

int state = GREEN;
int pedestrian_state = PEDESTRIAN_RED;

void *traffic_light_controller(void *arg) {
    int i = 0;
    while(1) {
        switch(state) {
            case GREEN:
                printf("Green light is on.\n");
                state = YELLOW;
                break;
            case YELLOW:
                printf("Yellow light is on.\n");
                state = RED;
                break;
            case RED:
                printf("Red light is on.\n");
                state = GREEN;
                break;
            default:
                printf("Invalid state.\n");
        }
        sleep(1);
        i++;
        if(i == 10) {
            state = PEDESTRIAN_GREEN;
            i = 0;
        }
    }
    return NULL;
}

void *pedestrian_controller(void *arg) {
    int i = 0;
    while(1) {
        switch(pedestrian_state) {
            case PEDESTRIAN_GREEN:
                printf("Pedestrian green light is on.\n");
                pedestrian_state = PEDESTRIAN_RED;
                break;
            case PEDESTRIAN_RED:
                printf("Pedestrian red light is on.\n");
                pedestrian_state = PEDESTRIAN_GREEN;
                break;
            default:
                printf("Invalid state.\n");
        }
        sleep(1);
        i++;
        if(i == 5) {
            pedestrian_state = PEDESTRIAN_RED;
            i = 0;
        }
    }
    return NULL;
}

int main() {
    pthread_t traffic_thread, pedestrian_thread;
    pthread_create(&traffic_thread, NULL, traffic_light_controller, NULL);
    pthread_create(&pedestrian_thread, NULL, pedestrian_controller, NULL);
    pthread_join(traffic_thread, NULL);
    pthread_join(pedestrian_thread, NULL);
    return 0;
}