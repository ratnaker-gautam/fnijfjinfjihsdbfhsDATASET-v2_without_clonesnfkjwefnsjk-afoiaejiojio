//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3
#define PEDESTRIAN 4

int main() {
    int state = RED;
    int pedestrian_state = PEDESTRIAN;
    int timer = 0;

    while (1) {
        printf("Current traffic light state: %d\n", state);
        printf("Current pedestrian light state: %d\n", pedestrian_state);

        if (state == RED) {
            printf("All cars must stop!\n");
        } else if (state == YELLOW) {
            printf("Cars can go if it's safe to do so.\n");
        } else if (state == GREEN) {
            printf("All cars can go!\n");
        } else if (state == PEDESTRIAN) {
            printf("Pedestrians can cross.\n");
        }

        if (timer == 0) {
            srand(time(NULL));
            int random_number = rand() % 5;

            if (random_number == 0) {
                state = RED;
            } else if (random_number == 1) {
                state = YELLOW;
            } else if (random_number == 2) {
                state = GREEN;
            } else if (random_number == 3) {
                state = PEDESTRIAN;
            } else {
                state = RED;
            }

            printf("Traffic light state changed to: %d\n", state);
        }

        timer++;

        if (timer == 10) {
            timer = 0;
        }

        sleep(1);
    }

    return 0;
}