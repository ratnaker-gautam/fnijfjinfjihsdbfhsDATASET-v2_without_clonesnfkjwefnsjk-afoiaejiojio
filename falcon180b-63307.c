//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

#define RED_LIGHT_SECONDS 20
#define YELLOW_LIGHT_SECONDS 5
#define GREEN_LIGHT_SECONDS 30

int main() {
    int currentLight = RED_LIGHT;
    int previousLight = RED_LIGHT;
    int lightDuration = RED_LIGHT_SECONDS;
    int pedestrianCount = 0;
    int carCount = 0;

    while (1) {
        printf("Current light: %d\n", currentLight);
        printf("Previous light: %d\n", previousLight);
        printf("Light duration: %d seconds\n", lightDuration);
        printf("Number of pedestrians waiting: %d\n", pedestrianCount);
        printf("Number of cars waiting: %d\n", carCount);

        if (currentLight == RED_LIGHT) {
            if (pedestrianCount == 0 && carCount == 0) {
                currentLight = GREEN_LIGHT;
                lightDuration = GREEN_LIGHT_SECONDS;
            }
        } else if (currentLight == GREEN_LIGHT) {
            if (pedestrianCount == 0 && carCount == 0) {
                currentLight = YELLOW_LIGHT;
                lightDuration = YELLOW_LIGHT_SECONDS;
            }
        } else if (currentLight == YELLOW_LIGHT) {
            if (pedestrianCount == 0 && carCount == 0) {
                currentLight = RED_LIGHT;
                lightDuration = RED_LIGHT_SECONDS;
            }
        }

        if (currentLight == RED_LIGHT) {
            pedestrianCount++;
        } else if (currentLight == GREEN_LIGHT) {
            carCount++;
        }

        if (currentLight!= previousLight) {
            printf("Light changed from %d to %d\n", previousLight, currentLight);
            previousLight = currentLight;
        }

        sleep(lightDuration);
    }

    return 0;
}