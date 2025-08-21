//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED 0
#define YELLOW 1
#define GREEN 2

#define SECONDS_PER_LIGHT 5
#define NUM_LIGHTS 4

int light_state[NUM_LIGHTS] = {RED, RED, RED, RED};
int current_light = 0;

void change_light() {
    int next_light = (current_light + 1) % NUM_LIGHTS;
    while (light_state[next_light] == RED) {
        next_light = (next_light + 1) % NUM_LIGHTS;
    }
    light_state[current_light] = RED;
    light_state[next_light] = GREEN;
    current_light = next_light;
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < NUM_LIGHTS; i++) {
        light_state[i] = rand() % 3;
    }

    while (1) {
        printf("Current light state:\n");
        for (int i = 0; i < NUM_LIGHTS; i++) {
            switch (light_state[i]) {
                case RED:
                    printf("Light %d is red\n", i+1);
                    break;
                case YELLOW:
                    printf("Light %d is yellow\n", i+1);
                    break;
                case GREEN:
                    printf("Light %d is green\n", i+1);
                    break;
            }
        }
        change_light();
        sleep(SECONDS_PER_LIGHT);
    }

    return 0;
}