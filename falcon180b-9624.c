//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

#define NUM_OF_LIGHTS 3
#define DELAY 3

int light_state[NUM_OF_LIGHTS] = {RED_LIGHT, RED_LIGHT, RED_LIGHT};
int light_index = 0;

void *traffic_light_controller(void *arg) {
    while (1) {
        printf("Current light state: %d\n", light_state[light_index]);
        sleep(DELAY);
        light_index = (light_index + 1) % NUM_OF_LIGHTS;
        switch (light_state[light_index]) {
            case RED_LIGHT:
                printf("Switching to yellow light...\n");
                light_state[light_index] = YELLOW_LIGHT;
                break;
            case YELLOW_LIGHT:
                printf("Switching to green light...\n");
                light_state[light_index] = GREEN_LIGHT;
                break;
            case GREEN_LIGHT:
                printf("Switching to red light...\n");
                light_state[light_index] = RED_LIGHT;
                break;
            default:
                break;
        }
    }
    return NULL;
}

int main() {
    pthread_t thread_id;
    int ret;

    ret = pthread_create(&thread_id, NULL, traffic_light_controller, NULL);
    if (ret!= 0) {
        printf("Error creating thread\n");
        exit(1);
    }
    pthread_join(thread_id, NULL);
    return 0;
}