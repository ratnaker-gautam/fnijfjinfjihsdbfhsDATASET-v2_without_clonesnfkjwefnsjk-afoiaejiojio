//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

#define GREEN_LIGHT_TIME 10
#define YELLOW_LIGHT_TIME 3

int current_light = RED_LIGHT;
int light_change_time = GREEN_LIGHT_TIME;

void *traffic_light_controller(void *arg) {
    while (1) {
        printf("Current light: %d\n", current_light);
        switch (current_light) {
            case RED_LIGHT:
                printf("Red light\n");
                current_light = GREEN_LIGHT;
                light_change_time = GREEN_LIGHT_TIME;
                break;
            case GREEN_LIGHT:
                printf("Green light\n");
                current_light = YELLOW_LIGHT;
                light_change_time = YELLOW_LIGHT_TIME;
                break;
            case YELLOW_LIGHT:
                printf("Yellow light\n");
                current_light = RED_LIGHT;
                light_change_time = GREEN_LIGHT_TIME;
                break;
        }
        sleep(light_change_time);
    }
    return NULL;
}

int main() {
    pthread_t thread_id;
    int ret = pthread_create(&thread_id, NULL, traffic_light_controller, NULL);
    if (ret!= 0) {
        printf("Error: unable to create thread, %d\n", ret);
        exit(-1);
    }
    while (1) {
        sleep(1);
    }
    return 0;
}