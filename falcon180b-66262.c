//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GREEN_LIGHT_SECONDS 5
#define YELLOW_LIGHT_SECONDS 3
#define RED_LIGHT_SECONDS 7

enum traffic_light_state {
    GREEN_LIGHT,
    YELLOW_LIGHT,
    RED_LIGHT
};

void print_light(enum traffic_light_state state) {
    switch (state) {
        case GREEN_LIGHT:
            printf("Go!\n");
            break;
        case YELLOW_LIGHT:
            printf("Slow down!\n");
            break;
        case RED_LIGHT:
            printf("Stop!\n");
            break;
    }
}

void change_light(enum traffic_light_state* state) {
    if (*state == GREEN_LIGHT) {
        *state = YELLOW_LIGHT;
    } else if (*state == YELLOW_LIGHT) {
        *state = RED_LIGHT;
    } else {
        *state = GREEN_LIGHT;
    }
}

int main() {
    enum traffic_light_state light_state = GREEN_LIGHT;
    int green_light_seconds_left = GREEN_LIGHT_SECONDS;
    int yellow_light_seconds_left = YELLOW_LIGHT_SECONDS;
    int red_light_seconds_left = RED_LIGHT_SECONDS;

    srand(time(NULL));

    while (1) {
        if (light_state == GREEN_LIGHT) {
            printf("Green light for %d seconds\n", green_light_seconds_left);
            if (green_light_seconds_left == 0) {
                change_light(&light_state);
                green_light_seconds_left = rand() % 10 + 5;
            } else {
                green_light_seconds_left--;
            }
        } else if (light_state == YELLOW_LIGHT) {
            printf("Yellow light for %d seconds\n", yellow_light_seconds_left);
            if (yellow_light_seconds_left == 0) {
                change_light(&light_state);
                yellow_light_seconds_left = rand() % 5 + 3;
            } else {
                yellow_light_seconds_left--;
            }
        } else {
            printf("Red light for %d seconds\n", red_light_seconds_left);
            if (red_light_seconds_left == 0) {
                change_light(&light_state);
                red_light_seconds_left = rand() % 7 + 5;
            } else {
                red_light_seconds_left--;
            }
        }

        if (light_state == GREEN_LIGHT) {
            print_light(light_state);
        }

        sleep(1);
    }

    return 0;
}