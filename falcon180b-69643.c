//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define GREEN_LIGHT 2
#define YELLOW_LIGHT 3
#define LIGHT_CHANGE_DELAY 5

// function prototypes
void initialize_lights(int* lights);
void print_lights(int* lights);
void change_light(int* lights);

int main() {
    int lights[3];
    initialize_lights(lights);
    while (1) {
        print_lights(lights);
        change_light(lights);
        sleep(LIGHT_CHANGE_DELAY);
    }
    return 0;
}

void initialize_lights(int* lights) {
    lights[0] = RED_LIGHT;
    lights[1] = RED_LIGHT;
    lights[2] = RED_LIGHT;
}

void print_lights(int* lights) {
    printf("Lights: ");
    for (int i = 0; i < 3; i++) {
        switch (lights[i]) {
            case RED_LIGHT:
                printf("R");
                break;
            case GREEN_LIGHT:
                printf("G");
                break;
            case YELLOW_LIGHT:
                printf("Y");
                break;
            default:
                printf("?");
        }
    }
    printf("\n");
}

void change_light(int* lights) {
    for (int i = 0; i < 3; i++) {
        switch (lights[i]) {
            case RED_LIGHT:
                lights[i] = GREEN_LIGHT;
                break;
            case GREEN_LIGHT:
                lights[i] = YELLOW_LIGHT;
                break;
            case YELLOW_LIGHT:
                lights[i] = RED_LIGHT;
                break;
            default:
                break;
        }
    }
}