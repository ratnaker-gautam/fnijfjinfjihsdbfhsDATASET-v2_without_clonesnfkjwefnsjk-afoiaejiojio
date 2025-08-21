//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define RED_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 3
#define GREEN_LIGHT_DURATION 15
#define TOTAL_LIGHT_DURATION (RED_LIGHT_DURATION + YELLOW_LIGHT_DURATION + GREEN_LIGHT_DURATION)

int main() {
    bool isRedLightOn = true;
    bool isYellowLightOn = false;
    bool isGreenLightOn = false;

    int redLightDuration = RED_LIGHT_DURATION;
    int yellowLightDuration = YELLOW_LIGHT_DURATION;
    int greenLightDuration = GREEN_LIGHT_DURATION;

    srand(time(0));

    while (true) {
        if (isRedLightOn) {
            printf("The red light is on.\n");
        } else if (isYellowLightOn) {
            printf("The yellow light is on.\n");
        } else if (isGreenLightOn) {
            printf("The green light is on.\n");
        }

        if (redLightDuration == 0) {
            isRedLightOn = false;
            isYellowLightOn = true;
            isGreenLightOn = false;
            redLightDuration = RED_LIGHT_DURATION;
            yellowLightDuration = YELLOW_LIGHT_DURATION;
            greenLightDuration = GREEN_LIGHT_DURATION;
        } else if (yellowLightDuration == 0) {
            isYellowLightOn = false;
            isGreenLightOn = true;
            isRedLightOn = false;
            yellowLightDuration = YELLOW_LIGHT_DURATION;
            greenLightDuration = GREEN_LIGHT_DURATION;
            redLightDuration = RED_LIGHT_DURATION;
        } else if (greenLightDuration == 0) {
            isGreenLightOn = false;
            isRedLightOn = true;
            isYellowLightOn = false;
            greenLightDuration = GREEN_LIGHT_DURATION;
            redLightDuration = RED_LIGHT_DURATION;
            yellowLightDuration = YELLOW_LIGHT_DURATION;
        } else {
            redLightDuration--;
            yellowLightDuration--;
            greenLightDuration--;
        }

        sleep(1);
    }

    return 0;
}