//MISTRAL-7B DATASET v1.0 Category: Smart home light control ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIGHTS 10
#define LIGHT_ON 1
#define LIGHT_OFF 0
#define CODE_LENGTH 5
#define PROTECTED_AREA __attribute__((section(".protected")))

// Protected structure for storing light state and code
struct Light {
    int state;
    char code[CODE_LENGTH];
};

PROTECTED_AREA
static struct Light lights[MAX_LIGHTS];

void init_lights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        strcpy(lights[i].code, "00000");
        lights[i].state = LIGHT_OFF;
    }
}

int check_code(int light_number, char* code) {
    if (light_number < 0 || light_number >= MAX_LIGHTS) {
        return -1;
    }

    if (strcmp(lights[light_number].code, code) != 0) {
        return -1;
    }

    return 0;
}

void set_light_state(int light_number, char* code, int state) {
    if (check_code(light_number, code) == -1) {
        printf("Error: Invalid code.\n");
        return;
    }

    lights[light_number].state = state;
}

void print_light_state(int light_number, char* code) {
    if (check_code(light_number, code) == -1) {
        printf("Error: Invalid code.\n");
        return;
    }

    printf("Light %d state: %s\n", light_number,
        lights[light_number].state == LIGHT_ON ? "On" : "Off");
}

int main() {
    init_lights();

    int light_number;
    char code[CODE_LENGTH];
    int state;

    while (1) {
        printf("Enter light number (0-%d): ", MAX_LIGHTS-1);
        scanf("%d", &light_number);

        printf("Enter your code: ");
        scanf("%s", code);

        printf("Enter new state (0-off, 1-on): ");
        scanf("%d", &state);

        set_light_state(light_number, code, state);
        print_light_state(light_number, code);
    }

    return 0;
}