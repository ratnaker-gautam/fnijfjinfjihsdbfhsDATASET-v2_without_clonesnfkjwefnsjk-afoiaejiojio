//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define RED 0
#define YELLOW 1
#define GREEN 2
#define PEDESTRIAN_RED 3
#define PEDESTRIAN_GREEN 4

int main() {
    int state = RED;
    int pedestrianState = PEDESTRIAN_RED;
    bool pedestrianButtonPressed = false;
    int timer = 0;

    while (true) {
        switch (state) {
            case RED:
                printf("Traffic light is red.\n");
                if (timer == 0) {
                    timer = 5;
                } else {
                    timer--;
                }
                if (timer == 0) {
                    state = GREEN;
                }
                break;
            case YELLOW:
                printf("Traffic light is yellow.\n");
                timer = 3;
                if (timer == 0) {
                    state = RED;
                }
                break;
            case GREEN:
                printf("Traffic light is green.\n");
                timer = 5;
                if (timer == 0) {
                    state = YELLOW;
                }
                break;
            case PEDESTRIAN_RED:
                printf("Pedestrian light is red.\n");
                if (pedestrianButtonPressed) {
                    pedestrianState = PEDESTRIAN_GREEN;
                }
                break;
            case PEDESTRIAN_GREEN:
                printf("Pedestrian light is green.\n");
                timer = 3;
                if (timer == 0) {
                    pedestrianState = PEDESTRIAN_RED;
                }
                break;
        }
        sleep(1);
    }
    return 0;
}