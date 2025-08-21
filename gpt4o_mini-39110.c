//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_LIGHTS 10
#define COMMAND_BUFFER 100

typedef enum {
    OFF,
    ON
} LightState;

typedef struct {
    char name[20];
    LightState state;
} SmartLight;

SmartLight lights[MAX_LIGHTS];
int light_count = 0;

void add_light(const char* name) {
    if (light_count < MAX_LIGHTS) {
        strcpy(lights[light_count].name, name);
        lights[light_count].state = OFF;
        light_count++;
        printf("Light '%s' added.\n", name);
    } else {
        printf("Cannot add more lights. Maximum limit reached.\n");
    }
}

void toggle_light(const char* name) {
    for (int i = 0; i < light_count; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].state = (lights[i].state == OFF) ? ON : OFF;
            printf("Light '%s' is now %s.\n", name, lights[i].state == ON ? "ON" : "OFF");
            return;
        }
    }
    printf("Light '%s' not found.\n", name);
}

void check_light_state(const char* name) {
    for (int i = 0; i < light_count; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            printf("Light '%s' is currently %s.\n", name, lights[i].state == ON ? "ON" : "OFF");
            return;
        }
    }
    printf("Light '%s' not found.\n", name);
}

void list_lights() {
    if (light_count == 0) {
        printf("No lights available.\n");
        return;
    }
    printf("Current Lights:\n");
    for (int i = 0; i < light_count; i++) {
        printf("- %s: %s\n", lights[i].name, lights[i].state == ON ? "ON" : "OFF");
    }
}

void print_help() {
    printf("Available commands:\n");
    printf("1. ADD <light_name>   - Add a new light\n");
    printf("2. TOGGLE <light_name> - Toggle the state of a light\n");
    printf("3. CHECK <light_name> - Check the current state of a light\n");
    printf("4. LIST               - List all lights\n");
    printf("5. EXIT               - Exit the program\n");
}

int main() {
    char command[COMMAND_BUFFER];
    printf("Welcome to Smart Home Light Control!\n");
    print_help();

    while (1) {
        printf(">>> ");
        fgets(command, COMMAND_BUFFER, stdin);
        
        // Remove newline character
        command[strcspn(command, "\n")] = 0;

        // Parse command
        char *action = strtok(command, " ");
        if (action == NULL) {
            continue;
        }

        if (strcmp(action, "ADD") == 0) {
            char *light_name = strtok(NULL, " ");
            if (light_name) {
                add_light(light_name);
            } else {
                printf("Please specify a light name to ADD.\n");
            }
        } else if (strcmp(action, "TOGGLE") == 0) {
            char *light_name = strtok(NULL, " ");
            if (light_name) {
                toggle_light(light_name);
            } else {
                printf("Please specify a light name to TOGGLE.\n");
            }
        } else if (strcmp(action, "CHECK") == 0) {
            char *light_name = strtok(NULL, " ");
            if (light_name) {
                check_light_state(light_name);
            } else {
                printf("Please specify a light name to CHECK.\n");
            }
        } else if (strcmp(action, "LIST") == 0) {
            list_lights();
        } else if (strcmp(action, "EXIT") == 0) {
            printf("Exiting Smart Home Light Control. Goodbye!\n");
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }
    }
    
    return 0;
}