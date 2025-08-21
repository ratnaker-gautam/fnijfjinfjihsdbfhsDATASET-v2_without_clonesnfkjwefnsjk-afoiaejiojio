//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2
#define PEDESTRIAN_LIGHT 3
#define RED_LIGHT_DURATION 30
#define YELLOW_LIGHT_DURATION 5
#define GREEN_LIGHT_DURATION 30
#define PEDESTRIAN_GREEN_DURATION 15
#define PEDESTRIAN_RED_DURATION 30

void light_controller(int current_light) {
    int next_light = (current_light + 1) % 4;
    int duration;

    switch(current_light) {
        case RED_LIGHT:
            duration = RED_LIGHT_DURATION;
            printf("Red light is on. Pedestrians should stop.\n");
            break;
        case YELLOW_LIGHT:
            duration = YELLOW_LIGHT_DURATION;
            printf("Yellow light is on. Pedestrians should prepare to stop.\n");
            break;
        case GREEN_LIGHT:
            duration = GREEN_LIGHT_DURATION;
            printf("Green light is on. Pedestrians should cross.\n");
            break;
        case PEDESTRIAN_LIGHT:
            duration = PEDESTRIAN_GREEN_DURATION;
            printf("Pedestrian light is on. Vehicles should stop.\n");
            break;
    }

    printf("Current light: %s\n", (current_light == RED_LIGHT)? "Red" : (current_light == YELLOW_LIGHT)? "Yellow" : (current_light == GREEN_LIGHT)? "Green" : "Pedestrian");
    printf("Next light: %s\n", (next_light == RED_LIGHT)? "Red" : (next_light == YELLOW_LIGHT)? "Yellow" : (next_light == GREEN_LIGHT)? "Green" : "Pedestrian");
    printf("Duration: %d seconds\n\n", duration);

    sleep(duration);

    light_controller(next_light);
}

int main() {
    srand(time(NULL));

    int start_light = rand() % 4;
    printf("Starting with %s light\n", (start_light == RED_LIGHT)? "Red" : (start_light == YELLOW_LIGHT)? "Yellow" : (start_light == GREEN_LIGHT)? "Green" : "Pedestrian");

    light_controller(start_light);

    return 0;
}