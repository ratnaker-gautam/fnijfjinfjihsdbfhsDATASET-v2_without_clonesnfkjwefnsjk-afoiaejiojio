//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3

#define SECONDS_PER_LIGHT 5
#define NUM_LIGHTS 3

void initialize_lights(int lights[]) {
    for (int i = 0; i < NUM_LIGHTS; i++) {
        lights[i] = RED_LIGHT;
    }
}

void print_lights(int lights[]) {
    for (int i = 0; i < NUM_LIGHTS; i++) {
        switch (lights[i]) {
            case RED_LIGHT:
                printf("R");
                break;
            case YELLOW_LIGHT:
                printf("Y");
                break;
            case GREEN_LIGHT:
                printf("G");
                break;
            default:
                printf("?");
                break;
        }
    }
    printf("\n");
}

void change_light(int lights[], int light_index) {
    switch (lights[light_index]) {
        case RED_LIGHT:
            lights[light_index] = GREEN_LIGHT;
            break;
        case YELLOW_LIGHT:
            lights[light_index] = RED_LIGHT;
            break;
        case GREEN_LIGHT:
            lights[light_index] = YELLOW_LIGHT;
            break;
        default:
            break;
    }
}

void traffic_light_controller(int lights[]) {
    srand(time(NULL));
    int light_index = rand() % NUM_LIGHTS;
    initialize_lights(lights);

    while (1) {
        print_lights(lights);
        change_light(lights, light_index);
        light_index = (light_index + 1) % NUM_LIGHTS;
        sleep(SECONDS_PER_LIGHT);
    }
}

int main() {
    int lights[NUM_LIGHTS];
    traffic_light_controller(lights);
    return 0;
}