//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define RED 0
#define YELLOW 1
#define GREEN 2
#define PED 3
#define CAR 4

int state = RED;
int car_state = 0;
int ped_state = 0;

void change_state() {
    switch (state) {
        case RED:
            state = GREEN;
            break;
        case GREEN:
            state = YELLOW;
            break;
        case YELLOW:
            state = RED;
            break;
    }
}

void change_ped_state() {
    if (ped_state == PED) {
        ped_state =!PED;
    }
}

void change_car_state() {
    if (car_state == CAR) {
        car_state =!CAR;
    }
}

int main() {
    while (1) {
        if (state == RED && car_state == CAR) {
            printf("Cars must stop\n");
        } else if (state == GREEN && car_state == CAR) {
            printf("Cars can go\n");
        } else if (state == YELLOW && car_state == CAR) {
            printf("Cars must slow down\n");
        } else if (state == RED && ped_state == PED) {
            printf("Pedestrians can cross\n");
        } else if (state == GREEN && ped_state == PED) {
            printf("Pedestrians must not cross\n");
        } else if (state == YELLOW && ped_state == PED) {
            printf("Pedestrians must hurry up\n");
        }
        change_state();
        change_ped_state();
        change_car_state();
        sleep(1);
    }
    return 0;
}