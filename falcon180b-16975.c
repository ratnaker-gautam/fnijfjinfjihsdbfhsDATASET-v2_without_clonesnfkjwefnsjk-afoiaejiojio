//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define RED_YELLOW_LIGHT 4
#define YELLOW_GREEN_LIGHT 5
#define GREEN_RED_LIGHT 6

int light_state = RED_LIGHT;
int green_duration = 30;
int yellow_duration = 5;

void *traffic_light_controller(void *arg) {
    while (1) {
        switch (light_state) {
            case RED_LIGHT:
                printf("Red light on\n");
                sleep(1);
                light_state = RED_YELLOW_LIGHT;
                break;
            case RED_YELLOW_LIGHT:
                printf("Yellow light on\n");
                sleep(1);
                light_state = GREEN_LIGHT;
                break;
            case GREEN_LIGHT:
                printf("Green light on\n");
                sleep(green_duration);
                light_state = YELLOW_GREEN_LIGHT;
                break;
            case YELLOW_GREEN_LIGHT:
                printf("Yellow light on\n");
                sleep(1);
                light_state = RED_LIGHT;
                break;
            default:
                printf("Invalid light state\n");
                exit(1);
        }
    }
}

int main() {
    pthread_t thread_id;
    int thread_status;

    printf("Traffic light controller started\n");
    thread_status = pthread_create(&thread_id, NULL, traffic_light_controller, NULL);
    if (thread_status!= 0) {
        printf("Error creating thread\n");
        exit(1);
    }

    while (1) {
        sleep(yellow_duration + green_duration);
        light_state = RED_LIGHT;
    }

    return 0;
}