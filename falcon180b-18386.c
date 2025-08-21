//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

#define RED_LIGHT_TIME 10
#define YELLOW_LIGHT_TIME 5
#define GREEN_LIGHT_TIME 15

int main() {
    int light = RED_LIGHT;
    int red_time = RED_LIGHT_TIME;
    int yellow_time = YELLOW_LIGHT_TIME;
    int green_time = GREEN_LIGHT_TIME;

    while (1) {
        switch (light) {
            case RED_LIGHT:
                printf("Red Light\n");
                red_time--;
                if (red_time == 0) {
                    light = YELLOW_LIGHT;
                    red_time = RED_LIGHT_TIME;
                    yellow_time = YELLOW_LIGHT_TIME;
                }
                break;
            case YELLOW_LIGHT:
                printf("Yellow Light\n");
                yellow_time--;
                if (yellow_time == 0) {
                    light = GREEN_LIGHT;
                    yellow_time = YELLOW_LIGHT_TIME;
                    green_time = GREEN_LIGHT_TIME;
                }
                break;
            case GREEN_LIGHT:
                printf("Green Light\n");
                green_time--;
                if (green_time == 0) {
                    light = YELLOW_LIGHT;
                    green_time = GREEN_LIGHT_TIME;
                    yellow_time = YELLOW_LIGHT_TIME;
                }
                break;
        }
        sleep(1);
    }

    return 0;
}