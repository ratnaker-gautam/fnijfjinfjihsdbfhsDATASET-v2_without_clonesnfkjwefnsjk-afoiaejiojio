//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2
#define PEDESTRIAN_GREEN 3
#define PEDESTRIAN_RED 4

int main() {
    int state = RED;
    int pedestrian_state = PEDESTRIAN_RED;
    int timer = 0;
    int pedestrian_timer = 0;

    while (1) {
        printf("Current state: %d\n", state);
        printf("Current pedestrian state: %d\n", pedestrian_state);

        switch (state) {
            case RED:
                printf("Red light for vehicles\n");
                printf("Green light for pedestrians\n");
                timer = 0;
                state = GREEN;
                break;
            case YELLOW:
                printf("Yellow light for vehicles\n");
                printf("Flashing red light for pedestrians\n");
                timer++;
                if (timer == 5) {
                    state = RED;
                    timer = 0;
                }
                break;
            case GREEN:
                printf("Green light for vehicles\n");
                printf("Red light for pedestrians\n");
                timer++;
                if (timer == 20) {
                    state = YELLOW;
                    timer = 0;
                }
                break;
            case PEDESTRIAN_GREEN:
                printf("Green light for pedestrians\n");
                printf("Red light for vehicles\n");
                pedestrian_timer++;
                if (pedestrian_timer == 10) {
                    pedestrian_state = PEDESTRIAN_RED;
                    pedestrian_timer = 0;
                }
                break;
            case PEDESTRIAN_RED:
                printf("Red light for pedestrians\n");
                printf("Green light for vehicles\n");
                pedestrian_timer++;
                if (pedestrian_timer == 20) {
                    pedestrian_state = PEDESTRIAN_GREEN;
                    pedestrian_timer = 0;
                }
                break;
        }

        sleep(1);
    }

    return 0;
}