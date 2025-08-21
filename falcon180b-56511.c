//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the time intervals for each light
#define GREEN_TIME 10
#define YELLOW_TIME 3
#define RED_TIME 15

// Define the light states
#define GREEN_LIGHT 1
#define YELLOW_LIGHT 2
#define RED_LIGHT 3

// Define the light variables
int current_light = GREEN_LIGHT;
int next_light = GREEN_LIGHT;
int light_state = 0;

// Define the function prototypes
void change_light(int new_light);
void update_light();

int main() {
    srand(time(NULL));
    while (1) {
        printf("Current light: %s\n", current_light == GREEN_LIGHT? "Green" : current_light == YELLOW_LIGHT? "Yellow" : "Red");
        update_light();
    }
    return 0;
}

void change_light(int new_light) {
    next_light = new_light;
    light_state = 1;
}

void update_light() {
    if (light_state == 1) {
        current_light = next_light;
        switch (next_light) {
            case GREEN_LIGHT:
                printf("Light changed to green\n");
                break;
            case YELLOW_LIGHT:
                printf("Light changed to yellow\n");
                break;
            case RED_LIGHT:
                printf("Light changed to red\n");
                break;
        }
        light_state = 0;
    }
}