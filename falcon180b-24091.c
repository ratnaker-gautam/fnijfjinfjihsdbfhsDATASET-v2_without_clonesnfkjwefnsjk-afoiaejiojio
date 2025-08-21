//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_GREEN 4
#define PEDESTRIAN_RED 5

int main() {
    int state = RED_LIGHT;
    int timer = 0;

    while(1) {
        switch(state) {
            case RED_LIGHT:
                printf("Red light is on\n");
                timer = 30;
                state = YELLOW_LIGHT;
                break;

            case YELLOW_LIGHT:
                printf("Yellow light is on\n");
                timer = 5;
                state = GREEN_LIGHT;
                break;

            case GREEN_LIGHT:
                printf("Green light is on\n");
                timer = 30;
                state = YELLOW_LIGHT;
                break;

            case PEDESTRIAN_GREEN:
                printf("Pedestrian green light is on\n");
                timer = 15;
                state = PEDESTRIAN_RED;
                break;

            case PEDESTRIAN_RED:
                printf("Pedestrian red light is on\n");
                timer = 30;
                state = PEDESTRIAN_GREEN;
                break;
        }

        if(timer > 0) {
            timer--;
        } else {
            switch(state) {
                case RED_LIGHT:
                    printf("Red light is off\n");
                    state = YELLOW_LIGHT;
                    break;

                case YELLOW_LIGHT:
                    printf("Yellow light is off\n");
                    state = GREEN_LIGHT;
                    break;

                case GREEN_LIGHT:
                    printf("Green light is off\n");
                    state = YELLOW_LIGHT;
                    break;

                case PEDESTRIAN_GREEN:
                    printf("Pedestrian green light is off\n");
                    state = PEDESTRIAN_RED;
                    break;

                case PEDESTRIAN_RED:
                    printf("Pedestrian red light is off\n");
                    state = PEDESTRIAN_GREEN;
                    break;
            }

            timer = 30;
        }

        sleep(1);
    }

    return 0;
}