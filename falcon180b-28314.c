//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3
#define PEDESTRIAN 4

int main() {
    int state = RED;
    int counter = 0;
    int pedestrian_counter = 0;

    while (1) {
        printf("Current state: %d\n", state);

        switch (state) {
            case RED:
                printf("Red light is on.\n");
                counter = 0;
                break;
            case YELLOW:
                printf("Yellow light is on.\n");
                counter++;
                if (counter == 5) {
                    state = RED;
                    counter = 0;
                }
                break;
            case GREEN:
                printf("Green light is on.\n");
                counter++;
                if (counter == 20) {
                    state = YELLOW;
                    counter = 0;
                }
                break;
            case PEDESTRIAN:
                printf("Pedestrian crossing is on.\n");
                pedestrian_counter++;
                if (pedestrian_counter == 10) {
                    state = GREEN;
                    pedestrian_counter = 0;
                }
                break;
        }

        sleep(1);
    }

    return 0;
}