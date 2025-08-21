//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4

#define LIGHT_CHANGE_INTERVAL 5 // in seconds

// Function prototypes
void init_lights(void);
void change_light(int* current_light);

int main(void) {
    int current_light = RED_LIGHT;
    srand(time(NULL));

    init_lights();

    while (1) {
        change_light(&current_light);
        printf("Current light: %d\n", current_light);
        sleep(LIGHT_CHANGE_INTERVAL);
    }

    return 0;
}

void init_lights(void) {
    printf("Initializing lights...\n");
    printf("Light 1: %s\n", (rand() % 2)? "on" : "off");
    printf("Light 2: %s\n", (rand() % 2)? "on" : "off");
    printf("Light 3: %s\n", (rand() % 2)? "on" : "off");
    printf("Light 4: %s\n", (rand() % 2)? "on" : "off");
}

void change_light(int* current_light) {
    int next_light;

    if (*current_light == RED_LIGHT) {
        next_light = YELLOW_LIGHT;
    } else if (*current_light == YELLOW_LIGHT) {
        next_light = GREEN_LIGHT;
    } else if (*current_light == GREEN_LIGHT) {
        next_light = PEDESTRIAN_LIGHT;
    } else if (*current_light == PEDESTRIAN_LIGHT) {
        next_light = RED_LIGHT;
    } else {
        next_light = RED_LIGHT;
    }

    *current_light = next_light;
}