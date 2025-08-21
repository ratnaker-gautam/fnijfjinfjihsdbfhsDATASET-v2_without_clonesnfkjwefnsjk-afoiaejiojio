//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: artistic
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

    while (1) {
        system("clear");

        printf("Current state: ");
        switch (state) {
            case RED:
                printf("Red light\n");
                break;
            case YELLOW:
                printf("Yellow light\n");
                break;
            case GREEN:
                printf("Green light\n");
                break;
            case PEDESTRIAN:
                printf("Pedestrian crossing\n");
                break;
        }

        printf("Press any key to change state...\n");
        getchar();

        switch (state) {
            case RED:
                state = GREEN;
                break;
            case YELLOW:
                state = RED;
                break;
            case GREEN:
                state = YELLOW;
                break;
            case PEDESTRIAN:
                state = RED;
                break;
        }

        counter++;
        if (counter == 10) {
            state = PEDESTRIAN;
            counter = 0;
        }

        sleep(1);
    }

    return 0;
}