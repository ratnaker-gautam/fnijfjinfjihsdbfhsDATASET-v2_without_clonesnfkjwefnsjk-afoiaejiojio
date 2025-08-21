//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 1
#define YELLOW_LIGHT 2
#define GREEN_LIGHT 3
#define PEDESTRIAN_LIGHT 4
#define NUM_LIGHTS 5

// Function prototypes
void initialize_lights(int lights[]);
void cycle_lights(int lights[], int current_light);
void change_light(int lights[], int light_number);

int main() {
    int lights[NUM_LIGHTS];
    int current_light = 0;

    srand(time(NULL));

    printf("Initializing lights...\n");
    initialize_lights(lights);

    while (1) {
        printf("Current light: %d\n", current_light);
        cycle_lights(lights, current_light);
        printf("\n");

        int random_light = rand() % NUM_LIGHTS;
        change_light(lights, random_light);
        current_light = (current_light + 1) % NUM_LIGHTS;
    }

    return 0;
}

void initialize_lights(int lights[]) {
    for (int i = 0; i < NUM_LIGHTS; i++) {
        lights[i] = rand() % NUM_LIGHTS;
    }
}

void cycle_lights(int lights[], int current_light) {
    printf("Light %d is now %d\n", current_light, lights[current_light]);

    switch (lights[current_light]) {
        case RED_LIGHT:
            lights[current_light] = YELLOW_LIGHT;
            break;
        case YELLOW_LIGHT:
            lights[current_light] = GREEN_LIGHT;
            break;
        case GREEN_LIGHT:
            lights[current_light] = RED_LIGHT;
            break;
        case PEDESTRIAN_LIGHT:
            lights[current_light] = (rand() % 3) + 1;
            break;
        default:
            lights[current_light] = RED_LIGHT;
            break;
    }
}

void change_light(int lights[], int light_number) {
    int new_light = rand() % NUM_LIGHTS;

    while (new_light == light_number) {
        new_light = rand() % NUM_LIGHTS;
    }

    lights[light_number] = new_light;
}