//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMAND_LENGTH 80
#define MAX_LIGHTS 50

typedef struct {
    char name[20];
    int level;
} Light;

int num_lights = 0;
Light lights[MAX_LIGHTS];

void add_light(char* name) {
    if (num_lights >= MAX_LIGHTS) {
        printf("Error: Maximum number of lights reached.\n");
        return;
    }

    strcpy(lights[num_lights].name, name);
    lights[num_lights].level = 0;
    num_lights++;
}

int get_light_index(char* name) {
    for (int i = 0; i < num_lights; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            return i;
        }
    }

    return -1;
}

void set_light_level(char* name, int level) {
    int index = get_light_index(name);

    if (index == -1) {
        printf("Error: Light not found.\n");
        return;
    }

    lights[index].level = level;
}

void print_lights() {
    printf("Lights:\n");

    for (int i = 0; i < num_lights; i++) {
        printf("%s: %d\n", lights[i].name, lights[i].level);
    }
}

int main() {
    add_light("Living Room");
    add_light("Kitchen");
    add_light("Bedroom");

    set_light_level("Living Room", 50);
    set_light_level("Kitchen", 75);
    set_light_level("Bedroom", 25);

    print_lights();

    return 0;
}