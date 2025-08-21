//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Claude Shannon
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
    int timer = 0;
    int cycle_time = 60;
    int pedestrian_cycle_time = 30;

    srand(time(NULL));

    while (1) {
        switch (state) {
            case RED:
                printf("Traffic Light: RED\n");
                printf("Pedestrian Light: RED\n");
                timer++;
                if (timer == cycle_time) {
                    state = GREEN;
                    pedestrian_state = PEDESTRIAN_GREEN;
                    timer = 0;
                }
                break;
            case GREEN:
                printf("Traffic Light: GREEN\n");
                printf("Pedestrian Light: RED\n");
                timer++;
                if (timer == cycle_time) {
                    state = YELLOW;
                    pedestrian_state = PEDESTRIAN_RED;
                    timer = 0;
                }
                break;
            case YELLOW:
                printf("Traffic Light: YELLOW\n");
                printf("Pedestrian Light: RED\n");
                timer++;
                if (timer == cycle_time) {
                    state = RED;
                    pedestrian_state = PEDESTRIAN_GREEN;
                    timer = 0;
                }
                break;
            case PEDESTRIAN_RED:
                printf("Traffic Light: -\n");
                printf("Pedestrian Light: RED\n");
                timer++;
                if (timer == pedestrian_cycle_time) {
                    pedestrian_state = PEDESTRIAN_GREEN;
                    timer = 0;
                }
                break;
            case PEDESTRIAN_GREEN:
                printf("Traffic Light: -\n");
                printf("Pedestrian Light: GREEN\n");
                timer++;
                if (timer == pedestrian_cycle_time) {
                    pedestrian_state = PEDESTRIAN_RED;
                    timer = 0;
                }
                break;
        }

        if (state == GREEN && pedestrian_state == PEDESTRIAN_RED) {
            printf("Emergency vehicle approaching, traffic light switches to red.\n");
            state = RED;
            timer = 0;
        }

        sleep(1);
    }

    return 0;
}