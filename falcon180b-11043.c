//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3

#define DELAY 1000000

int main() {
    int current_light = RED;
    int light_switch = 0;
    int pedestrian_switch = 0;
    int emergency_vehicle_switch = 0;

    while(1) {
        switch(current_light) {
            case RED:
                printf("The traffic light is red. Pedestrians can cross.\n");
                break;
            case YELLOW:
                printf("The traffic light is yellow. Pedestrians can cross with caution.\n");
                break;
            case GREEN:
                printf("The traffic light is green. Pedestrians cannot cross.\n");
                break;
        }

        if(light_switch == 1) {
            current_light = (current_light + 1) % 3;
            printf("Traffic light switched to %s\n", current_light == RED? "red" : current_light == YELLOW? "yellow" : "green");
        }

        if(pedestrian_switch == 1) {
            printf("Pedestrian crossing started.\n");
            usleep(DELAY);
            printf("Pedestrian crossing ended.\n");
        }

        if(emergency_vehicle_switch == 1) {
            printf("Emergency vehicle passing through.\n");
            current_light = GREEN;
        }

        usleep(1000000);
    }

    return 0;
}