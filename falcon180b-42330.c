//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

#define RED_LIGHT_TIME 5
#define YELLOW_LIGHT_TIME 3
#define GREEN_LIGHT_TIME 7
#define TOTAL_CYCLE_TIME (RED_LIGHT_TIME + YELLOW_LIGHT_TIME + GREEN_LIGHT_TIME)

void traffic_light_controller(int light_state, int duration) {
    printf("Current traffic light state: ");
    switch (light_state) {
        case RED_LIGHT:
            printf("Red\n");
            break;
        case YELLOW_LIGHT:
            printf("Yellow\n");
            break;
        case GREEN_LIGHT:
            printf("Green\n");
            break;
    }

    int current_time = 0;
    while (current_time < duration) {
        printf("Current time: %d seconds\n", current_time);
        current_time++;
        sleep(1);
    }
}

int main() {
    srand(time(NULL));

    int red_light_duration = rand() % (RED_LIGHT_TIME - 2) + 3;
    int yellow_light_duration = rand() % (YELLOW_LIGHT_TIME - 2) + 3;
    int green_light_duration = rand() % (GREEN_LIGHT_TIME - 2) + 3;

    int total_cycle_duration = RED_LIGHT_TIME + YELLOW_LIGHT_TIME + GREEN_LIGHT_TIME;

    printf("Traffic light cycle duration: %d seconds\n", total_cycle_duration);

    while (1) {
        traffic_light_controller(RED_LIGHT, red_light_duration);
        traffic_light_controller(YELLOW_LIGHT, yellow_light_duration);
        traffic_light_controller(GREEN_LIGHT, green_light_duration);

        printf("\n");
        printf("Total cycle duration: %d seconds\n", total_cycle_duration);
    }

    return 0;
}