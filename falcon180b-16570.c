//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MAX_LIGHTS 10
#define MAX_NAME_LEN 32

typedef struct {
    char name[MAX_NAME_LEN];
    uint8_t brightness;
} Light;

Light lights[MAX_LIGHTS];
int num_lights = 0;

void add_light(char *name) {
    if (num_lights >= MAX_LIGHTS) {
        printf("Error: Too many lights\n");
        return;
    }
    strncpy(lights[num_lights].name, name, MAX_NAME_LEN);
    lights[num_lights].brightness = 0;
    num_lights++;
}

void set_brightness(char *name, uint8_t brightness) {
    for (int i = 0; i < num_lights; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].brightness = brightness;
            return;
        }
    }
    printf("Error: Light not found\n");
}

void print_lights() {
    printf("Lights:\n");
    for (int i = 0; i < num_lights; i++) {
        printf("%s - %d\n", lights[i].name, lights[i].brightness);
    }
}

int main() {
    add_light("Living Room");
    add_light("Bedroom");
    set_brightness("Living Room", 50);
    set_brightness("Bedroom", 25);
    print_lights();
    return 0;
}