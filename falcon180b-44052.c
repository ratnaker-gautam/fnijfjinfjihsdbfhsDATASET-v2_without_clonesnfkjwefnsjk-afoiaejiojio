//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GREEN_LIGHT 1
#define YELLOW_LIGHT 2
#define RED_LIGHT 3

#define GREEN_LIGHT_DURATION 15
#define YELLOW_LIGHT_DURATION 5
#define RED_LIGHT_DURATION 25

int main() {
    int current_light = GREEN_LIGHT;
    int duration = 0;
    int countdown = 0;

    while (1) {
        switch (current_light) {
            case GREEN_LIGHT:
                printf("Green light is on.\n");
                duration = GREEN_LIGHT_DURATION;
                countdown = duration;
                break;
            case YELLOW_LIGHT:
                printf("Yellow light is on.\n");
                duration = YELLOW_LIGHT_DURATION;
                countdown = duration;
                break;
            case RED_LIGHT:
                printf("Red light is on.\n");
                duration = RED_LIGHT_DURATION;
                countdown = duration;
                break;
        }

        while (countdown > 0) {
            printf("Current light: %d\n", current_light);
            printf("Duration: %d seconds\n", duration);
            printf("Countdown: %d seconds\n", countdown);
            printf("Press enter to change the light...\n");
            fflush(stdout);
            getchar();

            countdown--;
            if (countdown == 0) {
                current_light = (current_light + 1) % 3;
                duration = (current_light == GREEN_LIGHT)? GREEN_LIGHT_DURATION : (current_light == YELLOW_LIGHT)? YELLOW_LIGHT_DURATION : RED_LIGHT_DURATION;
                countdown = duration;
            }
        }
    }

    return 0;
}