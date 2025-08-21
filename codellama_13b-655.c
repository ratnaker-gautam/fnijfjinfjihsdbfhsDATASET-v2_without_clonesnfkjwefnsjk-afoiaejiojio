//Code Llama-13B DATASET v1.0 Category: Traffic Light Controller ; Style: configurable
#include <stdio.h>
#include <stdlib.h>

#define RED 1
#define GREEN 2
#define YELLOW 3

typedef struct {
    int state;
    int duration;
    int next_state;
} light_t;

void set_light(light_t* light, int state) {
    light->state = state;
    light->duration = 0;
    light->next_state = -1;
}

void update_light(light_t* light) {
    light->duration++;
    if (light->duration >= 10) {
        light->state = light->next_state;
        light->duration = 0;
    }
}

int main() {
    light_t north_light;
    light_t south_light;
    light_t east_light;
    light_t west_light;

    set_light(&north_light, RED);
    set_light(&south_light, GREEN);
    set_light(&east_light, YELLOW);
    set_light(&west_light, RED);

    while (1) {
        update_light(&north_light);
        update_light(&south_light);
        update_light(&east_light);
        update_light(&west_light);

        printf("North: %d\n", north_light.state);
        printf("South: %d\n", south_light.state);
        printf("East: %d\n", east_light.state);
        printf("West: %d\n", west_light.state);

        sleep(1);
    }

    return 0;
}