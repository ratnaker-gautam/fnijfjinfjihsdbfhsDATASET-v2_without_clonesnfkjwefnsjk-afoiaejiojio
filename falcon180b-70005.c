//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

void initialize_lights() {
    printf("Initializing lights...\n");
    printf("Light 1: Red\n");
    printf("Light 2: Yellow\n");
    printf("Light 3: Green\n");
}

void change_light(int light_number, int new_light) {
    printf("Changing light %d to %d...\n", light_number, new_light);
}

void wait_for_light(int light_number) {
    printf("Waiting for light %d...\n", light_number);
}

void cross_road() {
    printf("Crossing road...\n");
}

int main() {
    srand(time(NULL));

    int traffic_light_state = RED_LIGHT;

    initialize_lights();

    while (1) {
        wait_for_light(traffic_light_state);

        int new_traffic_light_state = rand() % 3;

        if (new_traffic_light_state == traffic_light_state) {
            printf("Traffic light is still %d. Waiting...\n", traffic_light_state);
        } else {
            change_light(traffic_light_state, new_traffic_light_state);
            traffic_light_state = new_traffic_light_state;

            if (traffic_light_state == GREEN_LIGHT) {
                cross_road();
            } else {
                printf("Traffic light changed to %d. Waiting...\n", traffic_light_state);
            }
        }
    }

    return 0;
}