//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define RED_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 5
#define GREEN_LIGHT_DURATION 15

#define NUM_LIGHTS 3

int main() {
    int i;
    for (i = 0; i < NUM_LIGHTS; i++) {
        printf("Light %d starting up...\n", i + 1);
        sleep(1);
    }

    while (1) {
        printf("All lights are red. Get ready to race!\n");
        sleep(1);

        int red_light_duration = RED_LIGHT_DURATION;
        while (red_light_duration > 0) {
            printf("Red light for light %d is on.\n", 1);
            sleep(1);
            red_light_duration--;
        }

        printf("Yellow light for light 1 is on.\n");
        sleep(1);

        printf("Green light for light 1 is on.\n");
        sleep(1);

        red_light_duration = RED_LIGHT_DURATION;
        while (red_light_duration > 0) {
            printf("Red light for light %d is on.\n", 2);
            sleep(1);
            red_light_duration--;
        }

        printf("Yellow light for light 2 is on.\n");
        sleep(1);

        printf("Green light for light 2 is on.\n");
        sleep(1);

        red_light_duration = RED_LIGHT_DURATION;
        while (red_light_duration > 0) {
            printf("Red light for light %d is on.\n", 3);
            sleep(1);
            red_light_duration--;
        }

        printf("Yellow light for light 3 is on.\n");
        sleep(1);

        printf("Green light for light 3 is on.\n");
        sleep(1);
    }

    return 0;
}