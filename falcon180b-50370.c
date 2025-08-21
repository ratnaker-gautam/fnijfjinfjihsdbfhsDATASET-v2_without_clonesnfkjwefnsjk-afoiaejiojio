//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3

int main() {
    int state = RED;
    int timer = 0;
    int count = 0;

    while (1) {
        if (state == RED) {
            printf("Red light is on\n");
            count = 0;
            timer = rand() % 10 + 1;
        } else if (state == YELLOW) {
            printf("Yellow light is on\n");
            count++;
            if (count == 5) {
                state = RED;
                timer = rand() % 10 + 1;
                count = 0;
            }
        } else if (state == GREEN) {
            printf("Green light is on\n");
            count++;
            if (count == 15) {
                state = YELLOW;
                timer = rand() % 10 + 1;
                count = 0;
            }
        }

        if (timer > 0) {
            printf("Timer: %d\n", timer);
            timer--;
        } else {
            timer = rand() % 10 + 1;
            state++;
            count = 0;
        }

        sleep(1);
    }

    return 0;
}