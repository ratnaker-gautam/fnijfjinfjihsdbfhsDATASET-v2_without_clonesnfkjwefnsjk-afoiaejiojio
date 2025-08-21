//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: calm
#include <stdio.h>
#include <stdlib.h>

#define RED 0
#define YELLOW 1
#define GREEN 2

int main(void) {
    int cycle_time = 10; // in seconds
    int current_state = RED;
    int next_state = GREEN;
    int pedestrian_pressed = 0;
    int emergency_vehicles_detected = 0;
    int cycle_count = 0;
    int emergency_vehicle_count = 0;

    printf("Traffic light controller starting up...\n");

    while (1) {
        printf("Current state: ");
        switch (current_state) {
            case RED:
                printf("Red\n");
                break;
            case YELLOW:
                printf("Yellow\n");
                break;
            case GREEN:
                printf("Green\n");
                break;
            default:
                printf("Unknown\n");
        }

        if (pedestrian_pressed == 1) {
            printf("Pedestrian crossing detected\n");
            current_state = RED;
            next_state = GREEN;
        }

        if (emergency_vehicles_detected == 1) {
            printf("Emergency vehicle detected\n");
            current_state = RED;
            next_state = YELLOW;
        }

        if (cycle_count == cycle_time) {
            printf("Cycle complete\n");
            cycle_count = 0;

            if (current_state == RED) {
                current_state = GREEN;
            } else if (current_state == GREEN) {
                current_state = YELLOW;
            } else {
                current_state = RED;
            }
        }

        if (emergency_vehicle_count >= 3) {
            printf("Emergency vehicle priority active\n");
            current_state = RED;
            next_state = YELLOW;
        }

        if (current_state!= next_state) {
            printf("Changing state from %d to %d\n", current_state, next_state);
            current_state = next_state;
        }

        cycle_count++;
        emergency_vehicle_count++;

        sleep(1);
    }

    return 0;
}