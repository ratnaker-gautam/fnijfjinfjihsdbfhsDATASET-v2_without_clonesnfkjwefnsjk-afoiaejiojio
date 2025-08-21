//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

#define NSEC_PER_SEC 1000000000L

struct light {
    int state;
    int duration;
};

void init_light(struct light *light, int state, int duration) {
    light->state = state;
    light->duration = duration;
}

void change_light(struct light *light) {
    switch (light->state) {
        case RED_LIGHT:
            light->state = GREEN_LIGHT;
            break;
        case YELLOW_LIGHT:
            light->state = RED_LIGHT;
            break;
        case GREEN_LIGHT:
            light->state = YELLOW_LIGHT;
            break;
    }
}

int main() {
    struct light light;
    init_light(&light, RED_LIGHT, 30);

    while (1) {
        printf("Current light state: %d\n", light.state);
        fflush(stdout);

        switch (light.state) {
            case RED_LIGHT:
                printf("Stopping...\n");
                break;
            case YELLOW_LIGHT:
                printf("Slowing down...\n");
                break;
            case GREEN_LIGHT:
                printf("Go!\n");
                break;
        }

        sleep(light.duration);
        change_light(&light);
    }

    return 0;
}