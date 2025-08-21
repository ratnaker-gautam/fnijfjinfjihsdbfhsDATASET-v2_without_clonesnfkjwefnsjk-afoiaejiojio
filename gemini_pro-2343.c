//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: future-proof
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LIGHTS 10

typedef struct {
    int id;
    char *name;
    bool is_on;
} light_t;

light_t lights[MAX_LIGHTS];

void init_lights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        lights[i].id = i;
        lights[i].name = malloc(16);
        sprintf(lights[i].name, "Light %d", i);
        lights[i].is_on = false;
    }
}

void print_lights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        printf("%s (%d): %s\n", lights[i].name, lights[i].id, lights[i].is_on ? "On" : "Off");
    }
}

void toggle_light(int id) {
    if (id < 0 || id >= MAX_LIGHTS) {
        printf("Invalid light ID: %d\n", id);
        return;
    }

    lights[id].is_on = !lights[id].is_on;
}

void set_light_name(int id, char *name) {
    if (id < 0 || id >= MAX_LIGHTS) {
        printf("Invalid light ID: %d\n", id);
        return;
    }

    free(lights[id].name);
    lights[id].name = malloc(strlen(name) + 1);
    strcpy(lights[id].name, name);
}

int main() {
    init_lights();

    // Simulate user input
    char input[100];
    while (true) {
        printf("Enter a command (toggle <id>, name <id> <name>, print, exit): ");
        fgets(input, sizeof(input), stdin);

        // Parse the command
        char *command = strtok(input, " ");
        if (strcmp(command, "toggle") == 0) {
            int id = atoi(strtok(NULL, " "));
            toggle_light(id);
        } else if (strcmp(command, "name") == 0) {
            int id = atoi(strtok(NULL, " "));
            char *name = strtok(NULL, " ");
            set_light_name(id, name);
        } else if (strcmp(command, "print") == 0) {
            print_lights();
        } else if (strcmp(command, "exit") == 0) {
            break;
        } else {
            printf("Invalid command: %s\n", command);
        }
    }

    // Clean up
    for (int i = 0; i < MAX_LIGHTS; i++) {
        free(lights[i].name);
    }

    return 0;
}