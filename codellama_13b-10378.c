//Code Llama-13B DATASET v1.0 Category: Traffic Light Controller ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LIGHTS 3

typedef enum {
    RED,
    YELLOW,
    GREEN
} LightState;

typedef struct {
    LightState state;
    int duration;
} Light;

void init_lights(Light *lights) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        lights[i].state = RED;
        lights[i].duration = 0;
    }
}

void update_lights(Light *lights) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        lights[i].duration++;
    }
}

void print_lights(Light *lights) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        switch (lights[i].state) {
            case RED:
                printf("Red\n");
                break;
            case YELLOW:
                printf("Yellow\n");
                break;
            case GREEN:
                printf("Green\n");
                break;
        }
    }
}

int main() {
    srand(time(NULL));

    Light lights[MAX_LIGHTS];
    init_lights(lights);

    while (1) {
        update_lights(lights);
        print_lights(lights);
        sleep(1);
    }

    return 0;
}