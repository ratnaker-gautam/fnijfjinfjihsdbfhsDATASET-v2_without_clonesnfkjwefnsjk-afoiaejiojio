//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

#define RED_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 5
#define GREEN_LIGHT_DURATION 15

void change_light(int *current_light) {
    if (*current_light == RED_LIGHT) {
        *current_light = YELLOW_LIGHT;
    } else if (*current_light == YELLOW_LIGHT) {
        *current_light = GREEN_LIGHT;
    } else if (*current_light == GREEN_LIGHT) {
        *current_light = RED_LIGHT;
    }
}

int main() {
    int current_light = RED_LIGHT;
    int light_duration = RED_LIGHT_DURATION;

    while (1) {
        printf("Current light: %d\n", current_light);
        switch (current_light) {
            case RED_LIGHT:
                printf("Stop!\n");
                break;
            case YELLOW_LIGHT:
                printf("Slow down!\n");
                break;
            case GREEN_LIGHT:
                printf("Go!\n");
                break;
        }

        if (light_duration > 0) {
            printf("Light will change in %d seconds.\n", light_duration);
        } else {
            printf("Light will change now.\n");
        }

        change_light(&current_light);
        light_duration = rand() % 30 + 1;
        sleep(light_duration);
    }

    return 0;
}