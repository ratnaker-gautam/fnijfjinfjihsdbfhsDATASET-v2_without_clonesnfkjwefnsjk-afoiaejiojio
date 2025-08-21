//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4
#define NUM_OF_LIGHTS 4
#define DURATION_GREEN_LIGHT 10
#define DURATION_YELLOW_LIGHT 3
#define DURATION_RED_LIGHT 20
#define DURATION_PEDESTRIAN_LIGHT 15

int light_status[NUM_OF_LIGHTS] = {RED_LIGHT, RED_LIGHT, RED_LIGHT, RED_LIGHT};
int current_light = 0;

void change_light(int light) {
    light_status[current_light] = light;
    current_light = (current_light + 1) % NUM_OF_LIGHTS;
}

void *traffic_light_controller(void *arg) {
    int i, j;
    for (i = 0; i < 10; i++) {
        for (j = 0; j < NUM_OF_LIGHTS; j++) {
            change_light(GREEN_LIGHT);
            usleep(DURATION_GREEN_LIGHT * 1000000);
            change_light(YELLOW_LIGHT);
            usleep(DURATION_YELLOW_LIGHT * 1000000);
            change_light(RED_LIGHT);
            usleep(DURATION_RED_LIGHT * 1000000);
            change_light(PEDESTRIAN_LIGHT);
            usleep(DURATION_PEDESTRIAN_LIGHT * 1000000);
        }
    }
    return NULL;
}

int main() {
    pthread_t thread_id;
    int ret;
    ret = pthread_create(&thread_id, NULL, traffic_light_controller, NULL);
    if (ret!= 0) {
        printf("Error: unable to create thread, %d\n", ret);
        exit(-1);
    }
    printf("Traffic light controller is running...\n");
    while (1) {
        usleep(1000000);
    }
    return 0;
}