//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define RED_LIGHT 0
#define GREEN_LIGHT 1
#define YELLOW_LIGHT 2
#define PEDESTRIAN_LIGHT 3

int light_state = RED_LIGHT; // initialize to red light

void change_light(int new_state) {
    light_state = new_state;
    printf("Light changed to %d\n", light_state);
}

void pedestrian_button_pressed() {
    if (light_state!= PEDESTRIAN_LIGHT && light_state!= YELLOW_LIGHT) {
        change_light(PEDESTRIAN_LIGHT);
    }
}

void car_detected() {
    if (light_state == PEDESTRIAN_LIGHT) {
        change_light(YELLOW_LIGHT);
        printf("Cars detected, switching to yellow light\n");
    } else if (light_state == YELLOW_LIGHT) {
        change_light(RED_LIGHT);
        printf("Yellow light timed out, switching to red light\n");
    }
}

void main() {
    srand(time(NULL));

    while (1) {
        int event = rand() % 4; // generate random event (0-3)

        switch (event) {
            case 0:
                change_light(GREEN_LIGHT);
                printf("Green light\n");
                break;
            case 1:
                pedestrian_button_pressed();
                break;
            case 2:
                car_detected();
                break;
            case 3:
                change_light(RED_LIGHT);
                printf("Red light\n");
                break;
        }

        sleep(1); // wait for 1 second before next event
    }
}