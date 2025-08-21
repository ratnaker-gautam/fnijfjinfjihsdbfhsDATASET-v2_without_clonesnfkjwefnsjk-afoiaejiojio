//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2
#define PEDESTRIAN_GREEN 3
#define PEDESTRIAN_RED 4

int main() {
    int current_state = RED;
    int pedestrian_state = PEDESTRIAN_RED;
    int timer = 0;

    while (1) {
        printf("Current state: %d\n", current_state);
        printf("Pedestrian state: %d\n", pedestrian_state);

        switch (current_state) {
            case RED:
                printf("Traffic light is red.\n");
                if (timer == 10) {
                    current_state = GREEN;
                    pedestrian_state = PEDESTRIAN_RED;
                    timer = 0;
                } else {
                    timer++;
                }
                break;

            case YELLOW:
                printf("Traffic light is yellow.\n");
                if (timer == 5) {
                    current_state = RED;
                    pedestrian_state = PEDESTRIAN_GREEN;
                    timer = 0;
                } else {
                    timer++;
                }
                break;

            case GREEN:
                printf("Traffic light is green.\n");
                if (timer == 20) {
                    current_state = YELLOW;
                    pedestrian_state = PEDESTRIAN_RED;
                    timer = 0;
                } else {
                    timer++;
                }
                break;

            case PEDESTRIAN_GREEN:
                printf("Pedestrian light is green.\n");
                if (timer == 10) {
                    pedestrian_state = PEDESTRIAN_RED;
                    timer = 0;
                } else {
                    timer++;
                }
                break;

            case PEDESTRIAN_RED:
                printf("Pedestrian light is red.\n");
                if (timer == 20) {
                    pedestrian_state = PEDESTRIAN_GREEN;
                    timer = 0;
                } else {
                    timer++;
                }
                break;
        }

        sleep(1);
    }

    return 0;
}