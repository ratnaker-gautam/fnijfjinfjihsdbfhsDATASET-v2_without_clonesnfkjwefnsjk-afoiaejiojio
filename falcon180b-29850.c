//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2
#define PEDESTRIAN 3
#define ALL_RED 4
#define ALL_GREEN 5

// Function prototypes
void init(int *current_state);
void change_light(int *current_state);
void display_light(int current_state);

int main() {
    int current_state = RED;
    int cycle_time = 10; // In seconds
    int pedestrian_time = 30; // In seconds
    int all_red_time = 5; // In seconds

    init(&current_state);

    while (1) {
        change_light(&current_state);
        display_light(current_state);

        if (current_state == ALL_RED) {
            printf("All lights are red. Pedestrians can now cross.\n");
            sleep(pedestrian_time);
            current_state = ALL_GREEN;
        }

        sleep(cycle_time);
    }

    return 0;
}

void init(int *current_state) {
    *current_state = RED;
    printf("Traffic light initialized to red.\n");
}

void change_light(int *current_state) {
    int next_state;

    if (*current_state == RED) {
        next_state = GREEN;
    } else if (*current_state == GREEN) {
        next_state = YELLOW;
    } else if (*current_state == YELLOW) {
        next_state = RED;
    } else if (*current_state == PEDESTRIAN) {
        next_state = ALL_RED;
    } else if (*current_state == ALL_RED) {
        next_state = ALL_GREEN;
    }

    printf("Traffic light changed to %d.\n", next_state);
    *current_state = next_state;
}

void display_light(int current_state) {
    if (current_state == RED) {
        printf("Traffic light is red.\n");
    } else if (current_state == GREEN) {
        printf("Traffic light is green.\n");
    } else if (current_state == YELLOW) {
        printf("Traffic light is yellow.\n");
    } else if (current_state == PEDESTRIAN) {
        printf("Traffic light is pedestrian.\n");
    } else if (current_state == ALL_RED) {
        printf("Traffic light is all red.\n");
    } else if (current_state == ALL_GREEN) {
        printf("Traffic light is all green.\n");
    }
}