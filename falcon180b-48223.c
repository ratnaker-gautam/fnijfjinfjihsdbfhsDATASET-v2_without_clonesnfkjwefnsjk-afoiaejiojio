//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

int main() {
    int lightState = RED_LIGHT;
    int direction = 1; // 1 for clockwise, -1 for counter-clockwise
    int timer = 0;
    int secondsPerLight = 10;

    while (1) {
        system("clear");
        printf("Current direction: ");
        if (direction == 1) {
            printf("Clockwise\n");
        } else {
            printf("Counter-clockwise\n");
        }
        printf("Current light state: ");
        if (lightState == RED_LIGHT) {
            printf("Red\n");
        } else if (lightState == YELLOW_LIGHT) {
            printf("Yellow\n");
        } else {
            printf("Green\n");
        }
        printf("Timer: %d\n", timer);
        fflush(stdout);

        // Simulate the timer
        timer++;
        if (timer == secondsPerLight) {
            timer = 0;
            lightState++;
            if (lightState == GREEN_LIGHT) {
                direction = -1;
            } else if (lightState == RED_LIGHT) {
                direction = 1;
            }
        }

        // Simulate the direction change
        if (direction == 1) {
            lightState++;
            if (lightState == GREEN_LIGHT) {
                direction = -1;
            }
        } else {
            lightState--;
            if (lightState == RED_LIGHT) {
                direction = 1;
            }
        }

        // Sleep for a short time to simulate the timer
        usleep(100000);
    }

    return 0;
}