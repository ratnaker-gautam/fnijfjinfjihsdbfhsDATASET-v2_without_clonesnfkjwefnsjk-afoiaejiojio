//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

int main() {
    int current_light = RED_LIGHT;
    int timer = 0;
    int timer_max = 10; // seconds

    while(1) {
        printf("Current light: ");
        switch(current_light) {
            case RED_LIGHT:
                printf("Red\n");
                break;
            case YELLOW_LIGHT:
                printf("Yellow\n");
                break;
            case GREEN_LIGHT:
                printf("Green\n");
                break;
            default:
                printf("Unknown\n");
                break;
        }

        printf("Timer: %d\n", timer);

        if(timer == timer_max) {
            switch(current_light) {
                case RED_LIGHT:
                    current_light = GREEN_LIGHT;
                    break;
                case YELLOW_LIGHT:
                    current_light = RED_LIGHT;
                    break;
                case GREEN_LIGHT:
                    current_light = YELLOW_LIGHT;
                    break;
                default:
                    break;
            }
            timer = 0;
        }

        timer++;
        sleep(1);
    }

    return 0;
}