//Falcon2-11B DATASET v1.0 Category: Traffic Light Controller ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define GREEN_TIME 30
#define YELLOW_TIME 10
#define RED_TIME 20

void setLight(int light) {
    printf("Setting light to %d\n", light);
}

void changeLight(int light) {
    printf("Changing light from %d to %d\n", light, (light == 0? 1 : 0));
}

void checkStatus(int light) {
    printf("Current status: %d\n", light);
}

int main() {
    int currentLight = 0;

    setLight(currentLight);

    while (true) {
        checkStatus(currentLight);

        if (currentLight == 0) {
            setLight(1);
            printf("GREEN\n");
            usleep(GREEN_TIME * 1000);
            currentLight = 1;
        } else if (currentLight == 1) {
            setLight(2);
            printf("YELLOW\n");
            usleep(YELLOW_TIME * 1000);
            currentLight = 2;
        } else {
            setLight(0);
            printf("RED\n");
            usleep(RED_TIME * 1000);
            currentLight = 0;
        }

        if (currentLight == 2) {
            setLight(0);
            printf("YELLOW\n");
            usleep(YELLOW_TIME * 1000);
            currentLight = 0;
        }

        checkStatus(currentLight);
    }

    return 0;
}