//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

#define RED_LIGHT_SEC 10
#define YELLOW_LIGHT_SEC 3
#define GREEN_LIGHT_SEC 15

int main() {
    int current_light = RED_LIGHT;
    int countdown_sec = RED_LIGHT_SEC;

    while (1) {
        printf("Current light: ");
        switch (current_light) {
            case RED_LIGHT:
                printf("Red\n");
                break;
            case YELLOW_LIGHT:
                printf("Yellow\n");
                break;
            case GREEN_LIGHT:
                printf("Green\n");
                break;
        }

        printf("Countdown: %d\n", countdown_sec);
        if (countdown_sec == 0) {
            countdown_sec = RED_LIGHT_SEC;

            if (current_light == RED_LIGHT) {
                current_light = GREEN_LIGHT;
            } else if (current_light == GREEN_LIGHT) {
                current_light = YELLOW_LIGHT;
            } else {
                current_light = RED_LIGHT;
            }
        } else {
            countdown_sec--;
        }

        sleep(1);
    }

    return 0;
}