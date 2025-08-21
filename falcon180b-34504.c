//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

#define RED_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 3
#define GREEN_LIGHT_DURATION 15

int current_light = RED_LIGHT;
int timer = RED_LIGHT_DURATION;

void change_light() {
    if (current_light == RED_LIGHT) {
        current_light = YELLOW_LIGHT;
        timer = YELLOW_LIGHT_DURATION;
    } else if (current_light == YELLOW_LIGHT) {
        current_light = GREEN_LIGHT;
        timer = GREEN_LIGHT_DURATION;
    } else if (current_light == GREEN_LIGHT) {
        current_light = RED_LIGHT;
        timer = RED_LIGHT_DURATION;
    }
}

void print_light() {
    if (current_light == RED_LIGHT) {
        printf("RED LIGHT\n");
    } else if (current_light == YELLOW_LIGHT) {
        printf("YELLOW LIGHT\n");
    } else if (current_light == GREEN_LIGHT) {
        printf("GREEN LIGHT\n");
    }
}

int main() {
    srand(time(NULL));

    while (1) {
        print_light();
        change_light();
        timer--;

        if (timer == 0) {
            timer = RED_LIGHT_DURATION;
        }

        sleep(1);
    }

    return 0;
}