//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

#define RED_LIGHT_TIME 10
#define YELLOW_LIGHT_TIME 5
#define GREEN_LIGHT_TIME 15

#define TOTAL_TIME (RED_LIGHT_TIME + YELLOW_LIGHT_TIME + GREEN_LIGHT_TIME)

int main() {
    int current_light = RED_LIGHT;
    int current_time = 0;
    int total_cycles = 0;

    srand(time(NULL));

    printf("Traffic Light Controller\n");

    while (1) {
        switch (current_light) {
            case RED_LIGHT:
                printf("Current light: Red\n");
                current_time = 0;
                break;
            case YELLOW_LIGHT:
                printf("Current light: Yellow\n");
                current_time = 0;
                break;
            case GREEN_LIGHT:
                printf("Current light: Green\n");
                current_time = 0;
                break;
        }

        while (current_time < TOTAL_TIME) {
            printf("Current time: %d\n", current_time);
            current_time++;

            if (current_time == RED_LIGHT_TIME) {
                printf("Switching to yellow light\n");
                current_light = YELLOW_LIGHT;
            } else if (current_time == YELLOW_LIGHT_TIME) {
                printf("Switching to green light\n");
                current_light = GREEN_LIGHT;
            } else if (current_time == GREEN_LIGHT_TIME) {
                printf("Switching to red light\n");
                current_light = RED_LIGHT;
            }

            sleep(1);
        }

        total_cycles++;
        printf("\nTotal cycles completed: %d\n\n", total_cycles);
    }

    return 0;
}