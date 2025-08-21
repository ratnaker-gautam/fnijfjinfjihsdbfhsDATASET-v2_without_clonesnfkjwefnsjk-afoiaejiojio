//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 2
#define GREEN_LIGHT_DURATION 15
#define TOTAL_LIGHT_DURATION (RED_LIGHT_DURATION + YELLOW_LIGHT_DURATION + GREEN_LIGHT_DURATION)

void light_change(int* current_light) {
    int next_light;
    if (*current_light == 1) {
        next_light = 2;
    } else if (*current_light == 2) {
        next_light = 3;
    } else {
        next_light = 1;
    }
    *current_light = next_light;
}

void display_light(int light) {
    if (light == 1) {
        printf("Red light\n");
    } else if (light == 2) {
        printf("Yellow light\n");
    } else {
        printf("Green light\n");
    }
}

int main() {
    int current_light = 1;
    int time_left = RED_LIGHT_DURATION;

    srand(time(NULL));

    while (1) {
        printf("Current light: ");
        display_light(current_light);
        printf("Time left: %d seconds\n", time_left);

        if (time_left == 0) {
            light_change(&current_light);
            time_left = TOTAL_LIGHT_DURATION;
        } else {
            time_left--;
        }

        sleep(1);
    }

    return 0;
}