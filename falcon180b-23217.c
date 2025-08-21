//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define RED 1
#define YELLOW 2
#define GREEN 3
#define PEDESTRIAN 4
#define PEDESTRIAN_WAIT 5
#define PEDESTRIAN_WALK 6

int main() {
    int state = RED;
    int pedestrian_state = PEDESTRIAN_WAIT;
    int timer = 0;
    int timer_pedestrian = 0;

    while (1) {
        if (state == RED) {
            printf("The traffic light is red.\n");
            timer = 0;
            state = GREEN;
        } else if (state == GREEN) {
            printf("The traffic light is green.\n");
            timer++;
            if (timer == 10) {
                state = YELLOW;
                timer = 0;
            }
        } else if (state == YELLOW) {
            printf("The traffic light is yellow.\n");
            timer++;
            if (timer == 3) {
                state = RED;
                timer = 0;
            }
        }

        if (pedestrian_state == PEDESTRIAN_WAIT) {
            printf("Pedestrians must wait.\n");
            timer_pedestrian++;
            if (timer_pedestrian == 20) {
                pedestrian_state = PEDESTRIAN_WALK;
                timer_pedestrian = 0;
            }
        } else if (pedestrian_state == PEDESTRIAN_WALK) {
            printf("Pedestrians can walk.\n");
            timer_pedestrian++;
            if (timer_pedestrian == 10) {
                pedestrian_state = PEDESTRIAN_WAIT;
                timer_pedestrian = 0;
            }
        }

        usleep(100000);
    }

    return 0;
}