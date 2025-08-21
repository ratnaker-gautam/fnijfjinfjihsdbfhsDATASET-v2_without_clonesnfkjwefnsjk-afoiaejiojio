//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 1
#define YELLOW 2
#define GREEN 3

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4

void init();
void set_lights(int state);
void change_lights();
void pedestrian_button_pressed();

int main() {
    init();

    while (1) {
        change_lights();
        sleep(1);
    }

    return 0;
}

void init() {
    system("clear");
    printf("Traffic Light Controller\n");
    set_lights(RED_LIGHT);
}

void set_lights(int state) {
    switch (state) {
        case RED_LIGHT:
            printf("  RED  ");
            break;
        case YELLOW_LIGHT:
            printf(" YELLOW");
            break;
        case GREEN_LIGHT:
            printf("  GREEN");
            break;
        case PEDESTRIAN_LIGHT:
            printf(" PEDESTRIAN");
            break;
    }
}

void change_lights() {
    int new_state;

    srand(time(0));
    new_state = rand() % 4;

    if (new_state!= PEDESTRIAN_LIGHT) {
        set_lights(new_state);
    } else {
        printf("\nPedestrian button pressed.\n");
        pedestrian_button_pressed();
    }
}

void pedestrian_button_pressed() {
    int new_state;

    srand(time(0));
    new_state = rand() % 3;

    if (new_state == RED_LIGHT) {
        printf("\nPedestrian button pressed. Waiting for green light.\n");
    } else {
        set_lights(new_state);
    }
}