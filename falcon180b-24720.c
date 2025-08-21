//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2
#define PEDESTRIAN_RED 3
#define PEDESTRIAN_GREEN 4

int main() {
    int state = RED;
    int pedestrian_state = PEDESTRIAN_RED;
    int counter = 0;

    while (1) {
        if (state == RED) {
            printf("Traffic light is red\n");
            printf("Pedestrian light is red\n");
            counter++;
            if (counter == 10) {
                state = GREEN;
                pedestrian_state = PEDESTRIAN_GREEN;
                counter = 0;
            }
        } else if (state == GREEN) {
            printf("Traffic light is green\n");
            printf("Pedestrian light is red\n");
            counter++;
            if (counter == 20) {
                state = YELLOW;
                pedestrian_state = PEDESTRIAN_RED;
                counter = 0;
            }
        } else if (state == YELLOW) {
            printf("Traffic light is yellow\n");
            printf("Pedestrian light is red\n");
            counter++;
            if (counter == 5) {
                state = RED;
                pedestrian_state = PEDESTRIAN_GREEN;
                counter = 0;
            }
        }

        if (pedestrian_state == PEDESTRIAN_RED) {
            printf("Pedestrian light is red\n");
        } else if (pedestrian_state == PEDESTRIAN_GREEN) {
            printf("Pedestrian light is green\n");
        }

        sleep(1);
    }

    return 0;
}