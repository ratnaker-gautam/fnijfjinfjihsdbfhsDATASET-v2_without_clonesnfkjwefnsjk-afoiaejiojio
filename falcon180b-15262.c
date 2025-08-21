//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2
#define PED_WAIT 3
#define MAX_PED_WAIT 10
#define MAX_CYCLE_TIME 60

int cycle_time;
int current_light;
int ped_wait;

void start_cycle() {
    cycle_time = rand() % MAX_CYCLE_TIME + 1;
    current_light = RED;
    ped_wait = rand() % MAX_PED_WAIT + 1;
    printf("Cycle started. Light is red.\n");
    printf("Pedestrians must wait %d seconds before crossing.\n", ped_wait);
}

void change_light() {
    switch(current_light) {
        case RED:
            current_light = GREEN;
            printf("Light turned green.\n");
            break;
        case YELLOW:
            current_light = RED;
            printf("Light turned red.\n");
            break;
        case GREEN:
            current_light = YELLOW;
            printf("Light turned yellow.\n");
            break;
        case PED_WAIT:
            current_light = GREEN;
            printf("Pedestrians can now cross.\n");
            break;
    }
}

void traffic_light_controller() {
    srand(time(NULL));
    start_cycle();

    while(1) {
        sleep(cycle_time);
        change_light();
    }
}

int main() {
    traffic_light_controller();
    return 0;
}