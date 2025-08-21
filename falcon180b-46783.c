//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

#define RED_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 3
#define GREEN_LIGHT_DURATION 7

int main() {
    int state = RED_LIGHT;
    int duration = RED_LIGHT_DURATION;
    int countdown = duration;
    int pedestrians_waiting = 0;

    while (1) {
        system("clear");
        printf("Current State: ");
        switch (state) {
            case RED_LIGHT:
                printf("Red Light\n");
                break;
            case YELLOW_LIGHT:
                printf("Yellow Light\n");
                break;
            case GREEN_LIGHT:
                printf("Green Light\n");
                break;
        }
        printf("Duration: %d seconds\n", duration);
        printf("Countdown: %d seconds\n", countdown);
        printf("Pedestrians Waiting: %d\n", pedestrians_waiting);
        printf("\n");

        if (state == RED_LIGHT) {
            printf("Press's' to stop, 'p' to add pedestrians waiting\n");
            if (countdown == 0) {
                printf("Press 'g' to switch to green light\n");
            }
        } else if (state == YELLOW_LIGHT) {
            printf("Press 'g' to switch to green light\n");
            printf("Press 'r' to switch back to red light\n");
        } else if (state == GREEN_LIGHT) {
            printf("Press 'r' to switch to red light\n");
        }

        char input = getchar();
        switch (input) {
            case's':
                system("clear");
                printf("Traffic light stopped.\n");
                exit(0);
                break;
            case 'p':
                pedestrians_waiting++;
                break;
            case 'g':
                state = GREEN_LIGHT;
                duration = GREEN_LIGHT_DURATION;
                countdown = duration;
                pedestrians_waiting = 0;
                break;
            case 'r':
                state = RED_LIGHT;
                duration = RED_LIGHT_DURATION;
                countdown = duration;
                pedestrians_waiting = 0;
                break;
            default:
                printf("Invalid input.\n");
        }

        countdown--;
        if (countdown == 0) {
            state = (state == RED_LIGHT)? YELLOW_LIGHT : RED_LIGHT;
            duration = (state == YELLOW_LIGHT)? YELLOW_LIGHT_DURATION : RED_LIGHT_DURATION;
            countdown = duration;
        }
    }

    return 0;
}