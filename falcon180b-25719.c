//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3
#define PEDESTRIAN 4
#define RED_TIME 10
#define YELLOW_TIME 5
#define GREEN_TIME 15
#define PEDESTRIAN_TIME 20

int main() {
    int state = RED;
    int counter = 0;
    int pedestrian_counter = 0;

    while (1) {
        switch (state) {
            case RED:
                printf("The light is red.\n");
                if (counter == RED_TIME) {
                    state = GREEN;
                    counter = 0;
                } else {
                    counter++;
                }
                break;
            case YELLOW:
                printf("The light is yellow.\n");
                if (counter == YELLOW_TIME) {
                    state = RED;
                    counter = 0;
                } else {
                    counter++;
                }
                break;
            case GREEN:
                printf("The light is green.\n");
                if (counter == GREEN_TIME) {
                    state = YELLOW;
                    counter = 0;
                } else {
                    counter++;
                }
                break;
            case PEDESTRIAN:
                printf("The light is for pedestrians.\n");
                if (pedestrian_counter == PEDESTRIAN_TIME) {
                    state = RED;
                    pedestrian_counter = 0;
                } else {
                    pedestrian_counter++;
                }
                break;
            default:
                printf("Invalid state.\n");
        }

        if (state == PEDESTRIAN) {
            printf("Pedestrians are crossing.\n");
        } else {
            printf("Cars are moving.\n");
        }

        sleep(1);
    }

    return 0;
}