//Falcon2-11B DATASET v1.0 Category: Traffic Light Controller ; Style: lively
#include <stdio.h>
#include <unistd.h>

int main() {
    char trafficLight[3] = {'R', 'G', 'R'};
    int trafficLights[3] = {0, 1, 0};

    while (1) {
        printf("Current state: ");
        for (int i = 0; i < 3; i++) {
            printf("%c", trafficLight[i]);
        }
        printf("\n");

        if (trafficLights[0] == 0 && trafficLights[1] == 0 && trafficLights[2] == 0) {
            printf("All traffic lights are off.\n");
        } else if (trafficLights[0] == 0 && trafficLights[1] == 1 && trafficLights[2] == 0) {
            printf("Green light is on.\n");
        } else if (trafficLights[0] == 1 && trafficLights[1] == 0 && trafficLights[2] == 0) {
            printf("Red light is on.\n");
        } else if (trafficLights[0] == 1 && trafficLights[1] == 1 && trafficLights[2] == 0) {
            printf("Yellow light is on.\n");
        } else if (trafficLights[0] == 1 && trafficLights[1] == 1 && trafficLights[2] == 1) {
            printf("All traffic lights are on.\n");
        }

        usleep(50000);

        if (trafficLights[0] == 1 && trafficLights[1] == 1 && trafficLights[2] == 1) {
            trafficLights[0] = 0;
            trafficLights[1] = 0;
            trafficLights[2] = 0;
        } else if (trafficLights[0] == 1 && trafficLights[1] == 1 && trafficLights[2] == 0) {
            trafficLights[2] = 1;
            trafficLights[0] = 0;
            trafficLights[1] = 0;
        } else if (trafficLights[0] == 1 && trafficLights[1] == 0 && trafficLights[2] == 1) {
            trafficLights[2] = 0;
            trafficLights[0] = 1;
            trafficLights[1] = 0;
        } else if (trafficLights[0] == 1 && trafficLights[1] == 0 && trafficLights[2] == 0) {
            trafficLights[0] = 0;
            trafficLights[1] = 1;
            trafficLights[2] = 0;
        } else if (trafficLights[0] == 1 && trafficLights[1] == 1 && trafficLights[2] == 1) {
            trafficLights[0] = 0;
            trafficLights[1] = 0;
            trafficLights[2] = 0;
        }
    }

    return 0;
}