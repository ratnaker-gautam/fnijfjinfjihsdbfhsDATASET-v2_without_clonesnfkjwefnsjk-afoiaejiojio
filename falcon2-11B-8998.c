//Falcon2-11B DATASET v1.0 Category: Traffic Light Controller ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef enum {
    RED,
    YELLOW,
    GREEN
} LightState;

void init_lights(LightState *lights) {
    lights[0] = RED;
    lights[1] = GREEN;
    lights[2] = YELLOW;
}

void toggle_lights(LightState *lights) {
    lights[0] = (lights[0] == RED)? GREEN : RED;
    lights[1] = (lights[1] == GREEN)? RED : GREEN;
    lights[2] = (lights[2] == YELLOW)? GREEN : YELLOW;
}

void wait_for_switch(LightState *lights) {
    while (lights[0]!= RED) {
        printf(".");
        fflush(stdout);
        sleep(1);
    }
}

int main() {
    LightState lights[3];
    init_lights(lights);

    while (1) {
        printf("Switching traffic lights...\n");
        printf("Lights: %d %d %d\n", lights[0], lights[1], lights[2]);
        printf("Press enter to switch the lights.\n");
        getchar();

        toggle_lights(lights);
        wait_for_switch(lights);
        printf("Lights: %d %d %d\n", lights[0], lights[1], lights[2]);
        printf("Press enter to switch the lights.\n");
        getchar();

        toggle_lights(lights);
        wait_for_switch(lights);
        printf("Lights: %d %d %d\n", lights[0], lights[1], lights[2]);
        printf("Press enter to switch the lights.\n");
        getchar();
    }

    return 0;
}