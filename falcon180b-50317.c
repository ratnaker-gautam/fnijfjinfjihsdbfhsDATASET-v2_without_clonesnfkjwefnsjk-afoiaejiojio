//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define GREEN 2
#define YELLOW 3
#define PEDESTRIAN 4

#define NORTH_SOUTH 1
#define EAST_WEST 2
#define PEDESTRIAN_CROSSING 3

struct traffic_light {
    int state;
    int direction;
    int crossing;
};

void traffic_light_controller(struct traffic_light *tl) {
    int current_time = 0;
    int next_change_time = 0;

    while (1) {
        current_time++;

        if (current_time == next_change_time) {
            switch (tl->state) {
                case RED:
                    tl->state = GREEN;
                    break;
                case GREEN:
                    tl->state = YELLOW;
                    break;
                case YELLOW:
                    tl->state = RED;
                    break;
                case PEDESTRIAN:
                    tl->state = RED;
                    break;
            }

            next_change_time += 10;
        }

        if (tl->state == RED) {
            printf("Traffic light is red for %s direction and pedestrian crossing is closed.\n", tl->direction == NORTH_SOUTH? "north-south" : "east-west");
        } else if (tl->state == GREEN) {
            printf("Traffic light is green for %s direction and pedestrian crossing is open.\n", tl->direction == NORTH_SOUTH? "north-south" : "east-west");
        } else if (tl->state == YELLOW) {
            printf("Traffic light is yellow for %s direction and pedestrian crossing is closed.\n", tl->direction == NORTH_SOUTH? "north-south" : "east-west");
        } else if (tl->state == PEDESTRIAN) {
            printf("Pedestrian crossing is open for %s direction.\n", tl->direction == NORTH_SOUTH? "north-south" : "east-west");
        }
    }
}

int main() {
    struct traffic_light tl;

    tl.state = RED;
    tl.direction = NORTH_SOUTH;
    tl.crossing = PEDESTRIAN_CROSSING;

    traffic_light_controller(&tl);

    return 0;
}