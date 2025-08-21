//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

#define RED_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 3
#define GREEN_LIGHT_DURATION 20

int main() {
    int current_light = RED_LIGHT;
    int duration = RED_LIGHT_DURATION;
    int time_left = duration;
    int direction = 1;

    printf("Traffic light controller starting up...\n");
    srand(time(NULL));

    while (1) {
        printf("Current light: %d\n", current_light);
        printf("Time left: %d seconds\n", time_left);

        if (time_left == 0) {
            if (current_light == RED_LIGHT) {
                current_light = GREEN_LIGHT;
            } else if (current_light == GREEN_LIGHT) {
                current_light = YELLOW_LIGHT;
            } else {
                current_light = RED_LIGHT;
            }

            time_left = duration;
        }

        if (current_light == RED_LIGHT) {
            printf("Red light on.\n");
        } else if (current_light == YELLOW_LIGHT) {
            printf("Yellow light on.\n");
        } else {
            printf("Green light on.\n");
        }

        time_left--;
        sleep(1);
    }

    return 0;
}