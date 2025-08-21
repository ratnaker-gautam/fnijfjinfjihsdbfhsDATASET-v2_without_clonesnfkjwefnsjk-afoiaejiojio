//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2

#define CYCLE_TIME 10 // seconds
#define RED_TIME 3 // seconds
#define YELLOW_TIME 2 // seconds
#define GREEN_TIME (CYCLE_TIME - RED_TIME - YELLOW_TIME) // seconds

void setup() {
    srand(time(NULL));
    printf("Initializing traffic light...\n");
    printf("Cycle time: %d seconds\n", CYCLE_TIME);
    printf("Red time: %d seconds\n", RED_TIME);
    printf("Yellow time: %d seconds\n", YELLOW_TIME);
    printf("Green time: %d seconds\n", GREEN_TIME);
}

int main() {
    setup();

    int state = RED;
    int timer = RED_TIME;

    while (1) {
        switch (state) {
            case RED:
                printf("Traffic light is red.\n");
                break;
            case YELLOW:
                printf("Traffic light is yellow.\n");
                break;
            case GREEN:
                printf("Traffic light is green.\n");
                break;
            default:
                printf("Invalid traffic light state.\n");
        }

        if (timer > 0) {
            printf("Timer: %d seconds\n", timer);
            timer--;
        } else {
            state = (state + 1) % 3;
            timer = (state == RED)? RED_TIME : GREEN_TIME;
        }

        fflush(stdout);
        sleep(1);
    }

    return 0;
}