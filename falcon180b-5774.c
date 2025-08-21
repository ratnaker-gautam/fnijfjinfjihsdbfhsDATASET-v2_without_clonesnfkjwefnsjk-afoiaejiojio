//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LIGHTS 10
#define MAX_LIGHT_NAME_LEN 50

typedef struct {
    char name[MAX_LIGHT_NAME_LEN];
    bool is_on;
} Light;

Light lights[MAX_LIGHTS];
int num_lights = 0;

void add_light(const char *name) {
    if (num_lights >= MAX_LIGHTS) {
        printf("Error: Too many lights.\n");
        return;
    }
    strcpy(lights[num_lights].name, name);
    lights[num_lights].is_on = false;
    num_lights++;
}

void remove_light(int index) {
    if (index < 0 || index >= num_lights) {
        printf("Error: Invalid light index.\n");
        return;
    }
    num_lights--;
    if (index < num_lights) {
        memmove(&lights[index], &lights[index + 1], sizeof(Light) * (num_lights - index));
    }
}

void toggle_light(int index) {
    if (index < 0 || index >= num_lights) {
        printf("Error: Invalid light index.\n");
        return;
    }
    lights[index].is_on =!lights[index].is_on;
}

void turn_on_light(int index) {
    if (index < 0 || index >= num_lights) {
        printf("Error: Invalid light index.\n");
        return;
    }
    lights[index].is_on = true;
}

void turn_off_light(int index) {
    if (index < 0 || index >= num_lights) {
        printf("Error: Invalid light index.\n");
        return;
    }
    lights[index].is_on = false;
}

void print_lights() {
    printf("Lights:\n");
    for (int i = 0; i < num_lights; i++) {
        printf("%s: %s\n", lights[i].name, lights[i].is_on? "on" : "off");
    }
}

int main() {
    add_light("Living room lamp");
    add_light("Kitchen lights");
    add_light("Bedroom lights");
    print_lights();

    toggle_light(0);
    toggle_light(1);
    toggle_light(2);
    print_lights();

    remove_light(1);
    print_lights();

    turn_on_light(0);
    turn_off_light(2);
    print_lights();

    return 0;
}