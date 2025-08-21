//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

#define RED 0
#define YELLOW 1
#define GREEN 2

int main() {
    int state = RED;
    int timer = 0;
    int direction = 1;

    while (1) {
        if (state == RED) {
            timer++;
            if (timer == 10) {
                printf("Red light is on\n");
                state = GREEN;
                direction = -1;
                timer = 0;
            }
        }
        else if (state == GREEN) {
            timer++;
            if (timer == 10) {
                printf("Green light is on\n");
                state = YELLOW;
                direction = -1;
                timer = 0;
            }
        }
        else if (state == YELLOW) {
            timer++;
            if (timer == 5) {
                printf("Yellow light is on\n");
                state = RED;
                direction = 1;
                timer = 0;
            }
        }
        else {
            printf("Invalid state\n");
            exit(1);
        }

        if (direction == 1) {
            timer++;
        }
        else {
            timer--;
        }

        if (timer == 0) {
            state = RED;
            direction = 1;
            timer = 0;
        }
    }

    return 0;
}