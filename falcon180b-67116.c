//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

#define RED_LIGHT_DURATION 5 // Seconds
#define YELLOW_LIGHT_DURATION 3 // Seconds
#define GREEN_LIGHT_DURATION 7 // Seconds
#define TOTAL_CYCLE_DURATION (RED_LIGHT_DURATION + YELLOW_LIGHT_DURATION + GREEN_LIGHT_DURATION) // Seconds

void traffic_light(int light) {
    switch(light) {
        case RED_LIGHT:
            printf("Traffic Light: Red\n");
            break;
        case YELLOW_LIGHT:
            printf("Traffic Light: Yellow\n");
            break;
        case GREEN_LIGHT:
            printf("Traffic Light: Green\n");
            break;
    }
}

int main() {
    int current_light = RED_LIGHT;
    int cycle_count = 0;

    while(1) {
        traffic_light(current_light);

        switch(current_light) {
            case RED_LIGHT:
                current_light = GREEN_LIGHT;
                break;
            case YELLOW_LIGHT:
                current_light = RED_LIGHT;
                break;
            case GREEN_LIGHT:
                current_light = YELLOW_LIGHT;
                break;
        }

        cycle_count++;
        if(cycle_count == TOTAL_CYCLE_DURATION) {
            cycle_count = 0;
        }

        sleep(1);
    }

    return 0;
}