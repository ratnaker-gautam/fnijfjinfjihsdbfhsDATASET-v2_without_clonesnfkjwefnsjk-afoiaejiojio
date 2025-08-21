//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <signal.h>

// Define constants
#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

// Define global variables
int current_light = RED_LIGHT;
int light_duration[3] = {5, 3, 7}; // seconds
int light_index = 0;

void change_light(int new_light) {
    current_light = new_light;
    light_index = (light_index + 1) % 3; // cycle through lights
}

void update_light() {
    printf("Current light: ");
    switch(current_light) {
        case RED_LIGHT:
            printf("red\n");
            break;
        case YELLOW_LIGHT:
            printf("yellow\n");
            break;
        case GREEN_LIGHT:
            printf("green\n");
            break;
    }
}

void light_cycle() {
    while(1) {
        update_light();
        sleep(light_duration[light_index]);
        change_light((current_light + 1) % 3);
    }
}

int main() {
    srand(time(NULL));
    int random_light = rand() % 3;
    current_light = random_light;
    light_index = (light_index + 1) % 3; // start at next light

    signal(SIGINT, light_cycle); // set up signal handler

    while(1) {
        update_light();
        sleep(light_duration[light_index]);
        change_light((current_light + 1) % 3);
    }

    return 0;
}