//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LIGHTS 10

enum light_state {
    RED,
    YELLOW,
    GREEN
};

struct light {
    enum light_state state;
    int duration;
};

void init_lights(struct light* lights) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        lights[i].state = RED;
        lights[i].duration = rand() % 10 + 1;
    }
}

void change_light_state(struct light* lights, int light_index) {
    enum light_state next_state = (lights[light_index].state == RED)? YELLOW : (lights[light_index].state == YELLOW)? GREEN : RED;
    lights[light_index].state = next_state;
}

int main() {
    struct light lights[MAX_LIGHTS];
    init_lights(lights);

    while (1) {
        for (int i = 0; i < MAX_LIGHTS; i++) {
            printf("Light %d: ", i);
            switch (lights[i].state) {
                case RED:
                    printf("Red (%d)\n", lights[i].duration);
                    break;
                case YELLOW:
                    printf("Yellow (%d)\n", lights[i].duration);
                    break;
                case GREEN:
                    printf("Green (%d)\n", lights[i].duration);
                    break;
            }
        }

        for (int i = 0; i < MAX_LIGHTS; i++) {
            if (lights[i].state == RED) {
                lights[i].duration--;
                if (lights[i].duration == 0) {
                    change_light_state(lights, i);
                }
            } else if (lights[i].state == YELLOW) {
                lights[i].duration--;
                if (lights[i].duration == 0) {
                    change_light_state(lights, i);
                }
            } else if (lights[i].state == GREEN) {
                lights[i].duration--;
                if (lights[i].duration == 0) {
                    change_light_state(lights, i);
                }
            }
        }

        sleep(1);
    }

    return 0;
}