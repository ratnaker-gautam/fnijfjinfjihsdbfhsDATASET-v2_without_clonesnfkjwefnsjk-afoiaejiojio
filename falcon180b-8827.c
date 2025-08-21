//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2
#define PED_GREEN 3

int state = RED;
int ped_state = RED;

void change_state(int new_state) {
    state = new_state;
    printf("Traffic light state changed to %d\n", state);
}

void change_ped_state(int new_state) {
    ped_state = new_state;
    printf("Pedestrian light state changed to %d\n", ped_state);
}

void main() {
    int i = 0;
    while (1) {
        switch (state) {
            case RED:
                printf("Traffic light is red\n");
                change_state(YELLOW);
                break;
            case YELLOW:
                printf("Traffic light is yellow\n");
                change_state(GREEN);
                break;
            case GREEN:
                printf("Traffic light is green\n");
                change_state(RED);
                break;
            default:
                printf("Invalid traffic light state\n");
        }
        usleep(1000000);
        i++;
        if (i == 10) {
            i = 0;
            change_ped_state(PED_GREEN);
        }
    }
}