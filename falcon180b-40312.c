//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3
#define PEDESTRIAN 4
#define RED_TIME 10
#define YELLOW_TIME 3
#define GREEN_TIME 20
#define PED_TIME 15
#define TOTAL_TIME (RED_TIME + YELLOW_TIME + GREEN_TIME + PED_TIME)

void traffic_light(int state) {
    switch (state) {
        case RED:
            printf("🚦  Red light is on\n");
            break;
        case YELLOW:
            printf("🚥  Yellow light is on\n");
            break;
        case GREEN:
            printf("🚥  Green light is on\n");
            break;
        case PEDESTRIAN:
            printf("🚷  Pedestrian crossing light is on\n");
            break;
        default:
            printf("🚫  Invalid state\n");
            break;
    }
}

int main() {
    int state = RED;
    int timer = 0;

    srand(time(NULL));

    while (1) {
        traffic_light(state);

        if (state == RED) {
            timer++;
            if (timer == RED_TIME) {
                state = YELLOW;
                timer = 0;
            }
        } else if (state == YELLOW) {
            timer++;
            if (timer == YELLOW_TIME) {
                state = GREEN;
                timer = 0;
            }
        } else if (state == GREEN) {
            timer++;
            if (timer == GREEN_TIME) {
                state = YELLOW;
                timer = 0;
            }
        } else if (state == PEDESTRIAN) {
            timer++;
            if (timer == PED_TIME) {
                state = RED;
                timer = 0;
            }
        }

        sleep(1);
    }

    return 0;
}