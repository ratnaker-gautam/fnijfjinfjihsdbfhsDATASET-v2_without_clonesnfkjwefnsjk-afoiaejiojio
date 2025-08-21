//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <pthread.h>

#define MAX_CYCLES 10
#define RED_LIGHT_SECONDS 10
#define YELLOW_LIGHT_SECONDS 5
#define GREEN_LIGHT_SECONDS 15

enum light_state {
    RED,
    YELLOW,
    GREEN
};

struct traffic_light {
    enum light_state state;
    int cycle_countdown;
    pthread_t thread_id;
};

void *traffic_light_controller(void *data) {
    struct traffic_light *traffic_light = (struct traffic_light *) data;

    while (true) {
        if (traffic_light->state == RED) {
            printf("The light is currently red.\n");
            sleep(RED_LIGHT_SECONDS);
            traffic_light->state = YELLOW;
        } else if (traffic_light->state == YELLOW) {
            printf("The light is currently yellow.\n");
            sleep(YELLOW_LIGHT_SECONDS);
            traffic_light->state = GREEN;
        } else if (traffic_light->state == GREEN) {
            printf("The light is currently green.\n");
            sleep(GREEN_LIGHT_SECONDS);
            traffic_light->state = RED;
        }
    }

    return NULL;
}

int main() {
    struct traffic_light traffic_light = {
       .state = RED,
       .cycle_countdown = MAX_CYCLES
    };

    pthread_t thread_id;
    int ret = pthread_create(&thread_id, NULL, traffic_light_controller, (void *) &traffic_light);

    if (ret!= 0) {
        printf("Error creating thread.\n");
        exit(1);
    }

    printf("Press enter to stop the traffic light controller.\n");
    getchar();

    pthread_cancel(thread_id);
    pthread_join(thread_id, NULL);

    return 0;
}