//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

int main() {
    int current_light = RED_LIGHT;
    int light_duration[3] = {5, 3, 7};
    int total_duration = 0;
    int i;

    srand(time(NULL));

    for (i = 0; i < 3; i++) {
        total_duration += light_duration[i];
    }

    while (1) {
        printf("Current light: %d\n", current_light);

        switch (current_light) {
            case RED_LIGHT:
                printf("Stop!\n");
                break;
            case YELLOW_LIGHT:
                printf("Slow down!\n");
                break;
            case GREEN_LIGHT:
                printf("Go!\n");
                break;
            default:
                printf("Invalid light.\n");
        }

        if (current_light == GREEN_LIGHT) {
            current_light = YELLOW_LIGHT;
        } else if (current_light == YELLOW_LIGHT) {
            current_light = RED_LIGHT;
        } else {
            current_light = GREEN_LIGHT;
        }

        int random_duration = rand() % total_duration;

        if (random_duration == 0) {
            random_duration = 1;
        }

        printf("Next light in %d seconds.\n", random_duration);
        sleep(random_duration);
    }

    return 0;
}