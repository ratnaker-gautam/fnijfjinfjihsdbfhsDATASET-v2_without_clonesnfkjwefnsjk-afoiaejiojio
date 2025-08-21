//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define RED_LIGHT_SECONDS 15
#define YELLOW_LIGHT_SECONDS 5
#define GREEN_LIGHT_SECONDS 25

enum traffic_light_state {
    RED_LIGHT,
    YELLOW_LIGHT,
    GREEN_LIGHT,
    PEDESTRIAN_LIGHT
};

void *traffic_light_thread(void *arg) {
    enum traffic_light_state state = RED_LIGHT;
    int pedestrian_light_duration = 10;
    time_t start_time = time(NULL);
    time_t current_time;
    while (1) {
        current_time = time(NULL);
        if (difftime(current_time, start_time) >= pedestrian_light_duration) {
            state = PEDESTRIAN_LIGHT;
            start_time = current_time;
        }
        switch (state) {
            case RED_LIGHT:
                printf("Red light is on.\n");
                break;
            case YELLOW_LIGHT:
                printf("Yellow light is on.\n");
                break;
            case GREEN_LIGHT:
                printf("Green light is on.\n");
                break;
            case PEDESTRIAN_LIGHT:
                printf("Pedestrian light is on.\n");
                break;
        }
        sleep(1);
    }
    return NULL;
}

int main() {
    pthread_t traffic_light_thread_id;
    int ret;
    ret = pthread_create(&traffic_light_thread_id, NULL, traffic_light_thread, NULL);
    if (ret!= 0) {
        printf("Error: unable to create thread, %d\n", ret);
        exit(-1);
    }
    printf("Traffic light controller started.\n");
    while (1) {
        sleep(1);
    }
    return 0;
}