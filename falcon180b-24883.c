//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT_DURATION 10
#define YELLOW_LIGHT_DURATION 3
#define GREEN_LIGHT_DURATION 20
#define TOTAL_LIGHT_DURATION (RED_LIGHT_DURATION + YELLOW_LIGHT_DURATION + GREEN_LIGHT_DURATION)

void light_change(int* current_light, int* next_light) {
    int light_state = *current_light;
    printf("Current light is %d\n", light_state);
    switch(light_state) {
        case 0: // red light
            *next_light = 1; // switch to yellow light
            break;
        case 1: // yellow light
            *next_light = 2; // switch to green light
            break;
        case 2: // green light
            *next_light = 0; // switch to red light
            break;
        default:
            printf("Invalid light state: %d\n", light_state);
            exit(1);
    }
}

int main() {
    int current_light = 0; // start at red light
    int next_light = 0; // initialize to red light
    srand(time(NULL)); // seed random number generator with current time
    while(1) {
        light_change(&current_light, &next_light);
        printf("Next light is %d\n", next_light);
        int light_duration = rand() % TOTAL_LIGHT_DURATION + 1; // generate random light duration between 1 and TOTAL_LIGHT_DURATION
        printf("Light duration is %d seconds\n", light_duration);
        switch(current_light) {
            case 0:
                printf("Red light is on\n");
                break;
            case 1:
                printf("Yellow light is on\n");
                break;
            case 2:
                printf("Green light is on\n");
                break;
            default:
                printf("Invalid light state: %d\n", current_light);
                exit(1);
        }
        sleep(light_duration); // pause for light duration seconds
        current_light = next_light; // switch to next light
    }
    return 0;
}