//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define GREEN_LIGHT 1
#define YELLOW_LIGHT 2
#define PEDESTRIAN_LIGHT 3
#define NUM_LIGHTS 4

void init_lights(int lights[NUM_LIGHTS]) {
    for (int i = 0; i < NUM_LIGHTS; i++) {
        lights[i] = RED_LIGHT;
    }
}

void print_lights(int lights[NUM_LIGHTS]) {
    for (int i = 0; i < NUM_LIGHTS; i++) {
        printf("%d ", lights[i]);
    }
    printf("\n");
}

void change_light(int lights[NUM_LIGHTS], int light_num, int new_light) {
    lights[light_num] = new_light;
}

void change_all_lights(int lights[NUM_LIGHTS], int new_light) {
    for (int i = 0; i < NUM_LIGHTS; i++) {
        lights[i] = new_light;
    }
}

int main() {
    srand(time(NULL));

    int lights[NUM_LIGHTS] = {RED_LIGHT, GREEN_LIGHT, YELLOW_LIGHT, PEDESTRIAN_LIGHT};
    init_lights(lights);

    int num_cycles = 10;

    for (int i = 0; i < num_cycles; i++) {
        printf("Cycle %d:\n", i + 1);
        print_lights(lights);

        int random_light = rand() % NUM_LIGHTS;
        change_light(lights, random_light, (lights[random_light] + 1) % NUM_LIGHTS);

        if (lights[random_light] == GREEN_LIGHT && lights[1] == RED_LIGHT) {
            change_light(lights, 1, YELLOW_LIGHT);
        } else if (lights[random_light] == YELLOW_LIGHT && lights[1] == RED_LIGHT) {
            change_light(lights, 1, GREEN_LIGHT);
            change_light(lights, random_light, RED_LIGHT);
        }

        sleep(1);
    }

    return 0;
}