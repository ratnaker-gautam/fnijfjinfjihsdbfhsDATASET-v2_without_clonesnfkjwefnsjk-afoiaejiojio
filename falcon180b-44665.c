//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_LIGHTS 3
#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2
#define LIGHT_DELAY 5

void change_light(int *light, int new_light) {
    *light = new_light;
}

void print_lights() {
    printf("Current lights: ");
    for (int i = 0; i < NUM_LIGHTS; i++) {
        printf("%d ", i);
    }
    printf("\n");
}

int main() {
    int lights[NUM_LIGHTS] = {RED_LIGHT, RED_LIGHT, RED_LIGHT};
    int current_light = RED_LIGHT;

    srand(time(NULL));

    while (1) {
        print_lights();

        if (current_light == RED_LIGHT) {
            change_light(&lights[0], GREEN_LIGHT);
            change_light(&lights[1], YELLOW_LIGHT);
            change_light(&lights[2], RED_LIGHT);
            current_light = GREEN_LIGHT;
        } else if (current_light == YELLOW_LIGHT) {
            change_light(&lights[0], RED_LIGHT);
            change_light(&lights[1], GREEN_LIGHT);
            change_light(&lights[2], YELLOW_LIGHT);
            current_light = RED_LIGHT;
        } else if (current_light == GREEN_LIGHT) {
            change_light(&lights[0], YELLOW_LIGHT);
            change_light(&lights[1], RED_LIGHT);
            change_light(&lights[2], GREEN_LIGHT);
            current_light = YELLOW_LIGHT;
        }

        sleep(LIGHT_DELAY);
    }

    return 0;
}