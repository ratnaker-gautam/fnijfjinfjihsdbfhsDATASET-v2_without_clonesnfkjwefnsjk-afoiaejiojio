//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_LIGHTS 10

typedef enum {
    OFF,
    ON
} LightState;

typedef struct {
    char name[50];
    LightState state;
} SmartLight;

SmartLight lights[MAX_LIGHTS];
int light_count = 0;

void add_light(const char *name) {
    if (light_count < MAX_LIGHTS) {
        strncpy(lights[light_count].name, name, sizeof(lights[light_count].name) - 1);
        lights[light_count].state = OFF;
        light_count++;
        printf("Light '%s' added successfully!\n", name);
    } else {
        printf("Maximum light capacity reached. Cannot add more lights.\n");
    }
}

void remove_light(const char *name) {
    for (int i = 0; i < light_count; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i] = lights[light_count - 1];  // Move the last light to this spot
            light_count--;
            printf("Light '%s' removed successfully!\n", name);
            return;
        }
    }
    printf("Light '%s' not found!\n", name);
}

void list_lights() {
    if (light_count == 0) {
        printf("No lights available.\n");
        return;
    }
    printf("Current Lights:\n");
    for (int i = 0; i < light_count; i++) {
        printf("%s: %s\n", lights[i].name, lights[i].state == ON ? "ON" : "OFF");
    }
}

void toggle_light(const char *name) {
    for (int i = 0; i < light_count; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].state = (lights[i].state == ON) ? OFF : ON;
            printf("Light '%s' is now %s.\n", name, lights[i].state == ON ? "ON" : "OFF");
            return;
        }
    }
    printf("Light '%s' not found!\n", name);
}

void control_lights() {
    char command[100];
    char name[50];

    while (1) {
        printf("Enter command (add/remove/list/toggle/exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0;  // Remove trailing newline

        if (strcmp(command, "add") == 0) {
            printf("Enter light name: ");
            fgets(name, sizeof(name), stdin);
            name[strcspn(name, "\n")] = 0;  // Remove trailing newline
            add_light(name);
        } else if (strcmp(command, "remove") == 0) {
            printf("Enter light name: ");
            fgets(name, sizeof(name), stdin);
            name[strcspn(name, "\n")] = 0;  // Remove trailing newline
            remove_light(name);
        } else if (strcmp(command, "list") == 0) {
            list_lights();
        } else if (strcmp(command, "toggle") == 0) {
            printf("Enter light name: ");
            fgets(name, sizeof(name), stdin);
            name[strcspn(name, "\n")] = 0;  // Remove trailing newline
            toggle_light(name);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the smart home light control program.\n");
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }
    }
}

int main() {
    printf("Welcome to Smart Home Light Control System!\n");
    control_lights();
    return 0;
}