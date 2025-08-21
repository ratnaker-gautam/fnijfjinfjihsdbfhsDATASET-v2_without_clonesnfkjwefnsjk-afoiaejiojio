//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2

int main() {
    int lightState = RED;
    int lightDuration = 5;
    int greenDuration = 10;
    int yellowDuration = 5;

    srand(time(NULL));

    while (1) {
        switch (lightState) {
            case RED:
                printf("Red light is on for %d seconds\n", lightDuration);
                break;
            case YELLOW:
                printf("Yellow light is on for %d seconds\n", lightDuration);
                break;
            case GREEN:
                printf("Green light is on for %d seconds\n", greenDuration);
                break;
        }

        if (lightState == RED) {
            lightState = YELLOW;
        } else if (lightState == YELLOW) {
            lightState = GREEN;
        } else {
            lightState = RED;
        }

        int random = rand() % 3;
        if (random == 0) {
            lightDuration = 5;
        } else if (random == 1) {
            lightDuration = 7;
        } else {
            lightDuration = 10;
        }

        printf("Light duration is set to %d seconds\n", lightDuration);
        sleep(lightDuration);
    }

    return 0;
}