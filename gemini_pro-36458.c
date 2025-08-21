//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIGHTS 10

typedef struct {
    char name[20];
    int state; // 0 = off, 1 = on
} light;

light lights[MAX_LIGHTS];

void print_lights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        printf("%s: %s\n", lights[i].name, lights[i].state ? "on" : "off");
    }
}

void toggle_light(char *name) {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].state = !lights[i].state;
            break;
        }
    }
}

int main() {
    // Initialize the lights
    strcpy(lights[0].name, "Kitchen");
    lights[0].state = 0;
    strcpy(lights[1].name, "Living Room");
    lights[1].state = 0;
    strcpy(lights[2].name, "Bedroom");
    lights[2].state = 0;

    // Print the initial state of the lights
    printf("Initial state of the lights:\n");
    print_lights();

    // Toggle the Kitchen light
    printf("\nToggling the Kitchen light:\n");
    toggle_light("Kitchen");
    print_lights();

    // Toggle the Living Room light
    printf("\nToggling the Living Room light:\n");
    toggle_light("Living Room");
    print_lights();

    return 0;
}