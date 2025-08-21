//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2

#define LIGHT_CHANGE_INTERVAL 3 // in seconds
#define MAX_LIGHTS 4

int light_status[MAX_LIGHTS] = {RED_LIGHT, RED_LIGHT, RED_LIGHT, RED_LIGHT};
int current_light = 0;

void change_light() {
    int next_light = (current_light + 1) % MAX_LIGHTS;
    if (light_status[next_light] == RED_LIGHT) {
        light_status[next_light] = GREEN_LIGHT;
        light_status[current_light] = YELLOW_LIGHT;
    } else if (light_status[next_light] == YELLOW_LIGHT) {
        light_status[next_light] = RED_LIGHT;
        light_status[current_light] = GREEN_LIGHT;
    } else {
        light_status[next_light] = YELLOW_LIGHT;
        light_status[current_light] = RED_LIGHT;
    }
    current_light = next_light;
}

int main() {
    srand(time(0));
    int lights_on = 0;

    while (1) {
        printf("Current light: %d\n", current_light);
        if (lights_on == 0) {
            int start_light = rand() % MAX_LIGHTS;
            light_status[start_light] = GREEN_LIGHT;
            current_light = start_light;
            lights_on = 1;
        }

        change_light();

        for (int i = 0; i < MAX_LIGHTS; i++) {
            if (light_status[i] == GREEN_LIGHT) {
                printf("Light %d is green\n", i);
            } else if (light_status[i] == YELLOW_LIGHT) {
                printf("Light %d is yellow\n", i);
            } else {
                printf("Light %d is red\n", i);
            }
        }

        sleep(LIGHT_CHANGE_INTERVAL);
    }

    return 0;
}