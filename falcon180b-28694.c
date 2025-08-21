//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

int light_state = RED_LIGHT;
int light_duration_sec = 5;
int light_duration_nsec = 0;

void *traffic_light(void *arg) {
    while (1) {
        switch (light_state) {
            case RED_LIGHT:
                printf("Red light is on\n");
                break;
            case YELLOW_LIGHT:
                printf("Yellow light is on\n");
                break;
            case GREEN_LIGHT:
                printf("Green light is on\n");
                break;
        }
        sleep(light_duration_sec + light_duration_nsec / 1000000);

        if (light_state == RED_LIGHT) {
            light_state = GREEN_LIGHT;
        } else if (light_state == GREEN_LIGHT) {
            light_state = YELLOW_LIGHT;
        } else {
            light_state = RED_LIGHT;
        }
    }
    return NULL;
}

int main() {
    pthread_t thread_id;

    printf("Starting traffic light controller\n");

    pthread_create(&thread_id, NULL, traffic_light, NULL);

    while (1) {
        printf("Press enter to change the light\n");
        getchar();

        if (light_state == RED_LIGHT) {
            light_state = GREEN_LIGHT;
        } else if (light_state == GREEN_LIGHT) {
            light_state = YELLOW_LIGHT;
        } else {
            light_state = RED_LIGHT;
        }
    }

    return 0;
}