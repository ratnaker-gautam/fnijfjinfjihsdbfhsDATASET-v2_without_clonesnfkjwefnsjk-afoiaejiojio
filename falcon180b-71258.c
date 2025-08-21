//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

#define MIN_RED_TIME 5
#define MAX_RED_TIME 15
#define MIN_YELLOW_TIME 2
#define MAX_YELLOW_TIME 5
#define MIN_GREEN_TIME 15
#define MAX_GREEN_TIME 30

int main() {
    srand(time(NULL));

    int red_time = rand() % (MAX_RED_TIME - MIN_RED_TIME + 1) + MIN_RED_TIME;
    int yellow_time = rand() % (MAX_YELLOW_TIME - MIN_YELLOW_TIME + 1) + MIN_YELLOW_TIME;
    int green_time = rand() % (MAX_GREEN_TIME - MIN_GREEN_TIME + 1) + MIN_GREEN_TIME;

    printf("Traffic light controller initialized with red time %d seconds, yellow time %d seconds, and green time %d seconds.\n", red_time, yellow_time, green_time);

    int current_light = RED_LIGHT;
    int elapsed_time = 0;

    while (1) {
        elapsed_time++;

        if (current_light == RED_LIGHT) {
            if (elapsed_time >= red_time) {
                current_light = YELLOW_LIGHT;
                printf("Traffic light switched to yellow.\n");
            }
        } else if (current_light == YELLOW_LIGHT) {
            if (elapsed_time >= yellow_time) {
                current_light = GREEN_LIGHT;
                printf("Traffic light switched to green.\n");
            }
        } else if (current_light == GREEN_LIGHT) {
            if (elapsed_time >= green_time) {
                current_light = RED_LIGHT;
                printf("Traffic light switched to red.\n");
            }
        }

        sleep(1);
    }

    return 0;
}