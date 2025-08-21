//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2
#define PED_WAIT 3
#define PED_WALK 4
#define PED_STOP 5

int state = RED;
int ped_state = PED_STOP;
int ped_countdown = 0;

void traffic_light() {
    printf("Traffic Light: ");

    switch (state) {
        case RED:
            printf("Red\n");
            break;
        case YELLOW:
            printf("Yellow\n");
            break;
        case GREEN:
            printf("Green\n");
            break;
        default:
            printf("Unknown\n");
            break;
    }
}

void pedestrian_light() {
    printf("Pedestrian Light: ");

    switch (ped_state) {
        case PED_STOP:
            printf("Stop\n");
            break;
        case PED_WALK:
            printf("Walk\n");
            break;
        case PED_WAIT:
            printf("Wait\n");
            break;
        default:
            printf("Unknown\n");
            break;
    }
}

void update_lights() {
    if (state == RED) {
        state = YELLOW;
        ped_state = PED_WAIT;
        ped_countdown = 10;
    } else if (state == YELLOW) {
        state = GREEN;
        ped_state = PED_STOP;
        ped_countdown = 0;
    } else if (state == GREEN) {
        state = RED;
        ped_state = PED_WALK;
        ped_countdown = 20;
    }

    if (state == RED || state == GREEN) {
        ped_countdown--;
        if (ped_countdown == 0) {
            ped_state = PED_STOP;
        }
    }
}

int main() {
    srand(time(NULL));

    while (1) {
        traffic_light();
        pedestrian_light();
        update_lights();

        if (state == RED && ped_state == PED_STOP) {
            printf("Cars are stopped, pedestrians can cross.\n");
        } else if (state == GREEN && ped_state == PED_WALK) {
            printf("Cars are moving, pedestrians can cross.\n");
        } else {
            printf("Cars are moving, pedestrians must wait.\n");
        }

        printf("\n");
        sleep(1);
    }

    return 0;
}