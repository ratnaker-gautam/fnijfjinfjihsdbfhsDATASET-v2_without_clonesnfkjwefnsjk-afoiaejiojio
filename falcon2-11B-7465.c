//Falcon2-11B DATASET v1.0 Category: Traffic Light Controller ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Global variables
int red_light = 0;
int yellow_light = 0;
int green_light = 0;
int current_state = -1;

// Functions
void initialize_traffic_light() {
    red_light = 1;
    yellow_light = 1;
    green_light = 1;
    current_state = 0;
}

void switch_lights() {
    printf("Current state: %d\n", current_state);
    switch (current_state) {
        case 0:
            printf("Green light on\n");
            green_light = 0;
            current_state = 1;
            break;
        case 1:
            printf("Yellow light on\n");
            yellow_light = 0;
            current_state = 2;
            break;
        case 2:
            printf("Red light on\n");
            red_light = 0;
            current_state = 3;
            break;
        case 3:
            printf("Green light on\n");
            green_light = 0;
            current_state = 0;
            break;
        default:
            printf("Invalid state\n");
    }
}

void run_traffic_light() {
    initialize_traffic_light();
    switch_lights();
    switch_lights();
    switch_lights();
    switch_lights();
}

int main() {
    run_traffic_light();
    return 0;
}