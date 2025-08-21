//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

#define RED_LIGHT_DURATION 5
#define YELLOW_LIGHT_DURATION 3
#define GREEN_LIGHT_DURATION 7
#define TOTAL_DURATION (RED_LIGHT_DURATION + YELLOW_LIGHT_DURATION + GREEN_LIGHT_DURATION)

void init_traffic_light(int* current_light, int* duration) {
    *current_light = RED_LIGHT;
    *duration = RED_LIGHT_DURATION;
}

void change_traffic_light(int* current_light, int* duration) {
    switch (*current_light) {
        case RED_LIGHT:
            *current_light = GREEN_LIGHT;
            *duration = GREEN_LIGHT_DURATION;
            break;
        case YELLOW_LIGHT:
            *current_light = RED_LIGHT;
            *duration = RED_LIGHT_DURATION;
            break;
        case GREEN_LIGHT:
            *current_light = YELLOW_LIGHT;
            *duration = YELLOW_LIGHT_DURATION;
            break;
    }
}

void print_current_light(int current_light) {
    switch (current_light) {
        case RED_LIGHT:
            printf("Red light\n");
            break;
        case YELLOW_LIGHT:
            printf("Yellow light\n");
            break;
        case GREEN_LIGHT:
            printf("Green light\n");
            break;
    }
}

int main() {
    int current_light = RED_LIGHT;
    int duration = RED_LIGHT_DURATION;

    srand(time(NULL));

    while (1) {
        printf("Current light: ");
        print_current_light(current_light);

        if (duration > 0) {
            duration--;
        } else {
            change_traffic_light(&current_light, &duration);
        }

        sleep(1);
    }

    return 0;
}