//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define GREEN 1
#define YELLOW 2

#define RED_LIGHT "The light is red. Please stop."
#define GREEN_LIGHT "The light is green. Please go."
#define YELLOW_LIGHT "The light is yellow. Please slow down."

int main() {
    int current_light = RED;
    int light_duration = 10; // in seconds
    int light_countdown = 0;
    int light_change_interval = 150; // in seconds

    printf("Welcome to the traffic light controller!\n");

    while (1) {
        switch (current_light) {
            case RED:
                printf("%s\n", RED_LIGHT);
                light_countdown = light_duration;
                break;
            case GREEN:
                printf("%s\n", GREEN_LIGHT);
                light_countdown = light_duration;
                break;
            case YELLOW:
                printf("%s\n", YELLOW_LIGHT);
                light_countdown = 3; // in seconds
                break;
        }

        if (light_countdown > 0) {
            printf("Light will change in %d seconds.\n", light_countdown);
            light_countdown--;
        } else {
            printf("Light has changed!\n");
            current_light = (current_light + 1) % 3;
            light_countdown = light_duration;
        }

        sleep(1);
    }

    return 0;
}