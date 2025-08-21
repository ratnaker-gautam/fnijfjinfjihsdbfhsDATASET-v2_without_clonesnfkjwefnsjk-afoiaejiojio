//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define GREEN_LIGHT 1
#define YELLOW_LIGHT 2
#define RED_LIGHT 3
#define PEDESTRIAN_LIGHT 4

int light_state = GREEN_LIGHT;
int pedestrian_state = PEDESTRIAN_LIGHT;

void *traffic_light(void *arg) {
    while (1) {
        switch (light_state) {
            case GREEN_LIGHT:
                printf("Green Light\n");
                light_state = YELLOW_LIGHT;
                break;
            case YELLOW_LIGHT:
                printf("Yellow Light\n");
                light_state = RED_LIGHT;
                break;
            case RED_LIGHT:
                printf("Red Light\n");
                light_state = GREEN_LIGHT;
                break;
        }
        sleep(1);
    }
    return NULL;
}

void *pedestrian_light(void *arg) {
    while (1) {
        switch (pedestrian_state) {
            case PEDESTRIAN_LIGHT:
                printf("Pedestrian Light\n");
                pedestrian_state = PEDESTRIAN_LIGHT;
                break;
        }
        sleep(1);
    }
    return NULL;
}

int main() {
    pthread_t thread_id;
    int i;

    for (i = 0; i < 5; i++) {
        printf("Traffic Light: Green Light\n");
        sleep(1);
    }

    pthread_create(&thread_id, NULL, traffic_light, NULL);
    pthread_create(&thread_id, NULL, pedestrian_light, NULL);

    for (i = 0; i < 10; i++) {
        printf("Traffic Light: Red Light\n");
        sleep(1);
    }

    pthread_join(thread_id, NULL);
    pthread_join(thread_id, NULL);

    return 0;
}