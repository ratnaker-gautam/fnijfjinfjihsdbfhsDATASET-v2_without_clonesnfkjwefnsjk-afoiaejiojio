//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4

#define RED_LIGHT_TIME 30
#define YELLOW_LIGHT_TIME 5
#define GREEN_LIGHT_TIME 30
#define PEDESTRIAN_LIGHT_TIME 15

int main() {
    int currentLight = RED_LIGHT;
    int timer = 0;

    while (1) {
        switch (currentLight) {
            case RED_LIGHT:
                printf("Red light is on\n");
                timer = RED_LIGHT_TIME;
                break;
            case YELLOW_LIGHT:
                printf("Yellow light is on\n");
                timer = YELLOW_LIGHT_TIME;
                break;
            case GREEN_LIGHT:
                printf("Green light is on\n");
                timer = GREEN_LIGHT_TIME;
                break;
            case PEDESTRIAN_LIGHT:
                printf("Pedestrian light is on\n");
                timer = PEDESTRIAN_LIGHT_TIME;
                break;
            default:
                printf("No light is on\n");
                timer = 0;
                break;
        }

        if (timer > 0) {
            printf("Light will change in %d seconds\n", timer);
            timer--;
            sleep(1);
        } else {
            printf("Light has changed\n");
            switch (currentLight) {
                case RED_LIGHT:
                    currentLight = GREEN_LIGHT;
                    break;
                case YELLOW_LIGHT:
                    currentLight = RED_LIGHT;
                    break;
                case GREEN_LIGHT:
                    currentLight = YELLOW_LIGHT;
                    break;
                case PEDESTRIAN_LIGHT:
                    currentLight = RED_LIGHT;
                    break;
            }
            timer = 0;
        }
    }

    return 0;
}