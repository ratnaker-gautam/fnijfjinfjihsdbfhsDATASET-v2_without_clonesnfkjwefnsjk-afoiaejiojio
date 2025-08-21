//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3

#define LIGHT_CHANGE_TIME 5 // seconds

void light_change(int* current_light, int* timer);

int main() {
    int current_light = RED;
    int timer = LIGHT_CHANGE_TIME;

    while(1) {
        printf("Current light: ");
        switch(current_light) {
            case RED:
                printf("red\n");
                break;
            case YELLOW:
                printf("yellow\n");
                break;
            case GREEN:
                printf("green\n");
                break;
        }
        light_change(&current_light, &timer);
        sleep(1);
    }

    return 0;
}

void light_change(int* current_light, int* timer) {
    if(*current_light == RED) {
        *current_light = GREEN;
        *timer = LIGHT_CHANGE_TIME;
    }
    else if(*current_light == GREEN) {
        *current_light = YELLOW;
        *timer = LIGHT_CHANGE_TIME;
    }
    else if(*current_light == YELLOW) {
        *current_light = RED;
        *timer = LIGHT_CHANGE_TIME;
    }
    *timer--;
}