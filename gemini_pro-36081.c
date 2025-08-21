//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIGHTS 100

enum light_state {
    LIGHT_OFF,
    LIGHT_ON,
};

struct light {
    int id;
    enum light_state state;
};

struct smart_home {
    struct light lights[MAX_LIGHTS];
    int num_lights;
};

void smart_home_init(struct smart_home *home) {
    home->num_lights = 0;
}

void smart_home_add_light(struct smart_home *home, int id) {
    if (home->num_lights < MAX_LIGHTS) {
        home->lights[home->num_lights].id = id;
        home->lights[home->num_lights].state = LIGHT_OFF;
        home->num_lights++;
    }
}

void smart_home_set_light_state(struct smart_home *home, int id, enum light_state state) {
    for (int i = 0; i < home->num_lights; i++) {
        if (home->lights[i].id == id) {
            home->lights[i].state = state;
            break;
        }
    }
}

void smart_home_print_status(struct smart_home *home) {
    printf("Smart Home Status:\n");
    for (int i = 0; i < home->num_lights; i++) {
        printf("Light %d: %s\n", home->lights[i].id, home->lights[i].state == LIGHT_OFF ? "OFF" : "ON");
    }
}

int main() {
    struct smart_home home;
    smart_home_init(&home);

    smart_home_add_light(&home, 1);
    smart_home_add_light(&home, 2);
    smart_home_add_light(&home, 3);

    smart_home_set_light_state(&home, 1, LIGHT_ON);
    smart_home_set_light_state(&home, 3, LIGHT_ON);

    smart_home_print_status(&home);

    return 0;
}