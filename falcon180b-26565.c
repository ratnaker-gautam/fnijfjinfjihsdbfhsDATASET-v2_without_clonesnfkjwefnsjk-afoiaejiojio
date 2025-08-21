//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TRUE 1
#define FALSE 0

typedef struct {
    int state;
    int brightness;
} light_t;

typedef struct {
    int num_lights;
    light_t lights[10];
} home_t;

void init_home(home_t* home) {
    home->num_lights = 0;
}

int add_light(home_t* home, int state, int brightness) {
    if (home->num_lights >= 10) {
        return FALSE;
    }
    home->lights[home->num_lights].state = state;
    home->lights[home->num_lights].brightness = brightness;
    home->num_lights++;
    return TRUE;
}

int set_light_state(home_t* home, int light_index, int state) {
    if (light_index < 0 || light_index >= home->num_lights) {
        return FALSE;
    }
    home->lights[light_index].state = state;
    return TRUE;
}

int set_light_brightness(home_t* home, int light_index, int brightness) {
    if (light_index < 0 || light_index >= home->num_lights) {
        return FALSE;
    }
    home->lights[light_index].brightness = brightness;
    return TRUE;
}

void print_light_state(light_t light) {
    if (light.state == TRUE) {
        printf("Light is on\n");
    } else {
        printf("Light is off\n");
    }
}

int main() {
    home_t home;
    init_home(&home);

    add_light(&home, TRUE, 100);
    add_light(&home, TRUE, 50);
    add_light(&home, FALSE, 0);

    set_light_state(&home, 0, FALSE);
    set_light_brightness(&home, 1, 75);

    for (int i = 0; i < home.num_lights; i++) {
        print_light_state(home.lights[i]);
    }

    return 0;
}