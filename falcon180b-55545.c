//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

#define RED_LIGHT_DURATION 5
#define YELLOW_LIGHT_DURATION 3
#define GREEN_LIGHT_DURATION 7

int main() {
    int light_state = RED_LIGHT;
    int duration = RED_LIGHT_DURATION;
    int counter = 0;

    printf("Traffic Light Controller\n");

    while (1) {
        switch (light_state) {
            case RED_LIGHT:
                printf("Red Light\n");
                counter = 0;
                break;
            case YELLOW_LIGHT:
                printf("Yellow Light\n");
                counter = 0;
                break;
            case GREEN_LIGHT:
                printf("Green Light\n");
                counter = 0;
                break;
        }

        if (counter == duration) {
            switch (light_state) {
                case RED_LIGHT:
                    light_state = GREEN_LIGHT;
                    break;
                case YELLOW_LIGHT:
                    light_state = RED_LIGHT;
                    break;
                case GREEN_LIGHT:
                    light_state = YELLOW_LIGHT;
                    break;
            }
            counter = 0;
        }

        counter++;
        sleep(1);
    }

    return 0;
}