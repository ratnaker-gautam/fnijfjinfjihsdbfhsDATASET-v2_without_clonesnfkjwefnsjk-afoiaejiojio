//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

#define DURATION_RED_LIGHT 10
#define DURATION_YELLOW_LIGHT 3
#define DURATION_GREEN_LIGHT 7
#define TOTAL_DURATION (DURATION_RED_LIGHT + DURATION_YELLOW_LIGHT + DURATION_GREEN_LIGHT)

void change_light(int* current_light, int* next_light) {
    int temp = *current_light;
    *current_light = *next_light;
    *next_light = temp;
}

void display_light(int light) {
    switch (light) {
        case RED_LIGHT:
            printf("Red light is on\n");
            break;
        case YELLOW_LIGHT:
            printf("Yellow light is on\n");
            break;
        case GREEN_LIGHT:
            printf("Green light is on\n");
            break;
        default:
            printf("Invalid light\n");
            break;
    }
}

int main() {
    int current_light = RED_LIGHT;
    int next_light = GREEN_LIGHT;

    while (1) {
        display_light(current_light);
        sleep(DURATION_RED_LIGHT);

        change_light(&current_light, &next_light);

        if (current_light == RED_LIGHT) {
            next_light = YELLOW_LIGHT;
        } else if (current_light == YELLOW_LIGHT) {
            next_light = GREEN_LIGHT;
        } else if (current_light == GREEN_LIGHT) {
            next_light = RED_LIGHT;
        }
    }

    return 0;
}