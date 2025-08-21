//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2

#define GREEN_TIME 10 // in seconds
#define YELLOW_TIME 5 // in seconds
#define RED_TIME 15 // in seconds

int main() {
    int current_light = GREEN;
    int timer = GREEN_TIME;
    bool emergency_stop = false;

    while (!emergency_stop) {
        switch (current_light) {
            case GREEN:
                printf("Green light is on\n");
                break;
            case YELLOW:
                printf("Yellow light is on\n");
                break;
            case RED:
                printf("Red light is on\n");
                break;
            default:
                printf("Invalid light\n");
        }

        if (timer > 0) {
            printf("Timer: %d\n", timer);
            timer--;
        } else {
            switch (current_light) {
                case GREEN:
                    current_light = YELLOW;
                    timer = YELLOW_TIME;
                    break;
                case YELLOW:
                    current_light = RED;
                    timer = RED_TIME;
                    break;
                case RED:
                    current_light = GREEN;
                    timer = GREEN_TIME;
                    break;
            }
            printf("Light changed to %d\n", current_light);
        }

        if (current_light == RED && timer == 0) {
            printf("Emergency stop!\n");
            emergency_stop = true;
        }

        sleep(1);
    }

    return 0;
}