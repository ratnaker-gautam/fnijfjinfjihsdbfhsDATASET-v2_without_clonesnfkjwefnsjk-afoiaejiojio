//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define RED 1
#define YELLOW 2
#define GREEN 3
#define PEDESTRIAN 4
#define RED_YELLOW 5
#define YELLOW_GREEN 6

int main() {
    int state = RED;
    int counter = 0;
    int pedestrian_counter = 0;
    bool pedestrian_pressed = false;

    while (true) {
        printf("Current state: %d\n", state);

        if (state == RED) {
            printf("Red light is on\n");
        } else if (state == YELLOW) {
            printf("Yellow light is on\n");
        } else if (state == GREEN) {
            printf("Green light is on\n");
        } else if (state == PEDESTRIAN) {
            printf("Pedestrian light is on\n");
        } else if (state == RED_YELLOW) {
            printf("Red and yellow lights are on\n");
        } else if (state == YELLOW_GREEN) {
            printf("Yellow and green lights are on\n");
        }

        if (state == RED) {
            counter++;
            if (counter == 5) {
                state = GREEN;
                counter = 0;
            }
        } else if (state == GREEN) {
            counter++;
            if (counter == 5) {
                state = YELLOW;
                counter = 0;
            }
        } else if (state == YELLOW) {
            counter++;
            if (counter == 2) {
                state = RED;
                counter = 0;
            }
        } else if (state == PEDESTRIAN) {
            pedestrian_counter++;
            if (pedestrian_counter == 10) {
                state = RED_YELLOW;
                pedestrian_counter = 0;
            }
        } else if (state == RED_YELLOW) {
            counter++;
            if (counter == 2) {
                state = YELLOW_GREEN;
                counter = 0;
            }
        } else if (state == YELLOW_GREEN) {
            counter++;
            if (counter == 2) {
                state = GREEN;
                counter = 0;
            }
        }

        if (state == PEDESTRIAN) {
            if (!pedestrian_pressed) {
                printf("Pedestrian button pressed\n");
                pedestrian_pressed = true;
            }
        } else {
            pedestrian_pressed = false;
        }

        sleep(1);
    }

    return 0;
}