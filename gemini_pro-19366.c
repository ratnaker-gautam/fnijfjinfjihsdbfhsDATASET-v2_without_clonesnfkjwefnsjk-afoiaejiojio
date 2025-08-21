//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>

#define RED 0
#define YELLOW 1
#define GREEN 2

int main() {
    enum state {
        RED_TO_GREEN,
        GREEN_TO_YELLOW,
        YELLOW_TO_RED,
        ERROR
    };

    enum state current_state = RED_TO_GREEN;
    int time_remaining = 30;

    while (true) {
        switch (current_state) {
            case RED_TO_GREEN:
                printf("\n");
                printf("------------------------------------\n");
                printf("| The traffic light is now GREEN. |\n");
                printf("------------------------------------\n");
                printf("Time Remaining Seconds: %d\n", time_remaining);
                sleep(1);
                if (time_remaining <= 0) {
                    current_state = GREEN_TO_YELLOW;
                }
                time_remaining--;
                break;

            case GREEN_TO_YELLOW:
                printf("\n");
                printf("------------------------------------\n");
                printf("| The traffic light is now YELLOW. |\n");
                printf("------------------------------------\n");
                printf("Time Remaining Seconds: %d\n", time_remaining);
                sleep(1);
                if (time_remaining <= 0) {
                    current_state = YELLOW_TO_RED;
                }
                time_remaining--;
                break;

            case YELLOW_TO_RED:
                printf("\n");
                printf("------------------------------------\n");
                printf("| The traffic light is now RED. |\n");
                printf("------------------------------------\n");
                printf("Time Remaining Seconds: %d\n", time_remaining);
                sleep(1);
                if (time_remaining <= 0) {
                    current_state = RED_TO_GREEN;
                    time_remaining = 30;
                }
                time_remaining--;
                break;

            default:
                current_state = ERROR;
                printf("ERROR: Invalid state.\n");
                break;
        }
    }

    return 0;
}