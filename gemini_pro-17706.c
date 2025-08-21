//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define N_LIGHTS 3

typedef enum {
    RED,
    YELLOW,
    GREEN
} LIGHT_COLOR;

void update_lights(LIGHT_COLOR* lights, int current_light) {
    for (int i = 0; i < N_LIGHTS; i++) {
        if (i == current_light) {
            lights[i] = GREEN;
        } else {
            lights[i] = RED;
        }
    }
}

int main() {
    LIGHT_COLOR lights[N_LIGHTS];

    for (int i = 0; i < N_LIGHTS; i++) {
        lights[i] = RED;
    }

    while (1) {
        for (int i = 0; i < N_LIGHTS; i++) {
            update_lights(lights, i);

            for (int j = 0; j < N_LIGHTS; j++) {
                switch (lights[j]) {
                    case RED:
                        printf("R");
                        break;
                    case YELLOW:
                        printf("Y");
                        break;
                    case GREEN:
                        printf("G");
                        break;
                }
            }

            printf("\n");
            sleep(1);
        }
    }

    return 0;
}