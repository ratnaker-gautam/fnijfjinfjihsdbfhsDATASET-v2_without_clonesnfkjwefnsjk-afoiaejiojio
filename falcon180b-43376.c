//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

#define NUM_LANES 4
#define RED_LIGHT 0
#define GREEN_LIGHT 1
#define YELLOW_LIGHT 2
#define BLINKING_LIGHT 3

int lane_status[NUM_LANES] = { RED_LIGHT, RED_LIGHT, RED_LIGHT, RED_LIGHT };

void *traffic_light_controller(void *lane_number) {
    int lane = *(int *) lane_number;

    while (1) {
        switch (lane_status[lane]) {
            case RED_LIGHT:
                lane_status[lane] = GREEN_LIGHT;
                printf("Lane %d: Green Light\n", lane + 1);
                break;
            case GREEN_LIGHT:
                lane_status[lane] = YELLOW_LIGHT;
                printf("Lane %d: Yellow Light\n", lane + 1);
                break;
            case YELLOW_LIGHT:
                lane_status[lane] = RED_LIGHT;
                printf("Lane %d: Red Light\n", lane + 1);
                break;
            case BLINKING_LIGHT:
                lane_status[lane] = GREEN_LIGHT;
                printf("Lane %d: Green Light\n", lane + 1);
                break;
        }

        usleep(1000000);
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_LANES];

    for (int i = 0; i < NUM_LANES; i++) {
        pthread_create(&threads[i], NULL, traffic_light_controller, (void *) &i);
    }

    while (1) {
        usleep(1000000);
    }

    return 0;
}