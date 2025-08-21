//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

#define RED_TIME 10
#define YELLOW_TIME 3
#define GREEN_TIME 20

int main() {
    int light_state = RED_LIGHT;
    int red_time = RED_TIME;
    int yellow_time = YELLOW_TIME;
    int green_time = GREEN_TIME;

    while (1) {
        switch (light_state) {
            case RED_LIGHT:
                printf("Red light is on.\n");
                break;
            case YELLOW_LIGHT:
                printf("Yellow light is on.\n");
                break;
            case GREEN_LIGHT:
                printf("Green light is on.\n");
                break;
            default:
                break;
        }

        if (light_state == RED_LIGHT) {
            red_time--;
            if (red_time == 0) {
                light_state = YELLOW_LIGHT;
                red_time = RED_TIME;
                yellow_time = YELLOW_TIME;
            }
        } else if (light_state == YELLOW_LIGHT) {
            yellow_time--;
            if (yellow_time == 0) {
                light_state = GREEN_LIGHT;
                yellow_time = YELLOW_TIME;
                green_time = GREEN_TIME;
            }
        } else if (light_state == GREEN_LIGHT) {
            green_time--;
            if (green_time == 0) {
                light_state = RED_LIGHT;
                green_time = GREEN_TIME;
                yellow_time = YELLOW_TIME;
            }
        }

        sleep(1);
    }

    return 0;
}