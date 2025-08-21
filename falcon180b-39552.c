//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

#define RED_TIME 5
#define YELLOW_TIME 3
#define GREEN_TIME 7

int main() {
    int current_light = RED_LIGHT;
    int time_left = RED_TIME;

    printf("Traffic Light Controller\n");

    while(1) {
        switch(current_light) {
            case RED_LIGHT:
                printf("Red Light\n");
                time_left = RED_TIME;
                break;
            case YELLOW_LIGHT:
                printf("Yellow Light\n");
                time_left = YELLOW_TIME;
                break;
            case GREEN_LIGHT:
                printf("Green Light\n");
                time_left = GREEN_TIME;
                break;
        }

        if(time_left == 0) {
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
            }

            time_left = current_light * 10;
        }

        printf("Time left: %d\n", time_left);
        fflush(stdout);
        time_left--;
        sleep(1);
    }

    return 0;
}