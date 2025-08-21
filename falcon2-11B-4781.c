//Falcon2-11B DATASET v1.0 Category: Smart home light control ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_NUM_LIGHTS 5

typedef struct light {
    int id;
    char name[20];
    int state;
} light_t;

typedef struct light_list {
    light_t lights[MAX_NUM_LIGHTS];
    int num_lights;
} light_list_t;

light_list_t get_light_list() {
    light_list_t light_list;
    light_list.num_lights = 0;
    return light_list;
}

void add_light(light_list_t* light_list, int id, const char* name, int state) {
    if (light_list->num_lights >= MAX_NUM_LIGHTS) {
        fprintf(stderr, "Too many lights. Max is %d\n", MAX_NUM_LIGHTS);
        exit(1);
    }

    light_t* light = &light_list->lights[light_list->num_lights];
    strncpy(light->name, name, sizeof(light->name));
    light->id = id;
    light->state = state;

    light_list->num_lights++;
}

void print_light_list(light_list_t* light_list) {
    for (int i = 0; i < light_list->num_lights; i++) {
        printf("Light %d: %s, state: %d\n", i, light_list->lights[i].name, light_list->lights[i].state);
    }
}

void set_light_state(light_list_t* light_list, int id, int state) {
    for (int i = 0; i < light_list->num_lights; i++) {
        if (light_list->lights[i].id == id) {
            light_list->lights[i].state = state;
            return;
        }
    }

    fprintf(stderr, "Light %d not found\n", id);
    exit(1);
}

void toggle_light_state(light_list_t* light_list, int id) {
    if (light_list->lights[id].state == 0) {
        set_light_state(light_list, id, 1);
    } else {
        set_light_state(light_list, id, 0);
    }
}

int main(int argc, char** argv) {
    light_list_t light_list = get_light_list();
    add_light(&light_list, 1, "Living Room", 0);
    add_light(&light_list, 2, "Kitchen", 0);
    add_light(&light_list, 3, "Bedroom", 0);
    add_light(&light_list, 4, "Bathroom", 0);
    add_light(&light_list, 5, "Garage", 0);

    print_light_list(&light_list);
    set_light_state(&light_list, 1, 1);
    set_light_state(&light_list, 3, 0);
    toggle_light_state(&light_list, 2);

    return 0;
}