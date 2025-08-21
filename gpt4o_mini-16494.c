//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_LIGHTS 10
#define ON 1
#define OFF 0

typedef struct {
    char name[30];
    int state;
} Light;

Light lights[MAX_LIGHTS];
int light_count = 0;

void add_light(const char* name) {
    if (light_count < MAX_LIGHTS) {
        strncpy(lights[light_count].name, name, sizeof(lights[light_count].name) - 1);
        lights[light_count].state = OFF;
        light_count++;
        printf("Light '%s' added.\n", name);
    } else {
        printf("Light limit reached. Cannot add more lights.\n");
    }
}

void toggle_light(const char* name) {
    for (int i = 0; i < light_count; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].state = !lights[i].state; // Toggle the state
            printf("Light '%s' is now %s.\n", 
                   name, lights[i].state == ON ? "ON" : "OFF");
            return;
        }
    }
    printf("Light '%s' not found.\n", name);
}

void turn_on_light(const char* name) {
    for (int i = 0; i < light_count; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].state = ON;
            printf("Light '%s' turned ON.\n", name);
            return;
        }
    }
    printf("Light '%s' not found.\n", name);
}

void turn_off_light(const char* name) {
    for (int i = 0; i < light_count; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].state = OFF;
            printf("Light '%s' turned OFF.\n", name);
            return;
        }
    }
    printf("Light '%s' not found.\n", name);
}

void list_lights() {
    printf("Current lights in the system:\n");
    for (int i = 0; i < light_count; i++) {
        printf(" - %s: %s\n", lights[i].name, 
               lights[i].state == ON ? "ON" : "OFF");
    }
}

void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

int main() {
    char command[50];
    char light_name[30];

    add_light("Living Room");
    add_light("Kitchen");
    add_light("Bedroom");
    add_light("Bathroom");

    printf("Smart Home Light Control System\n");
    printf("Commands: toggle <name>, turn_on <name>, turn_off <name>, list, exit\n");

    while (1) {
        printf("Enter command: ");
        fgets(command, sizeof(command), stdin);

        if (sscanf(command, "toggle %s", light_name) == 1) {
            toggle_light(light_name);
        } else if (sscanf(command, "turn_on %s", light_name) == 1) {
            turn_on_light(light_name);
        } else if (sscanf(command, "turn_off %s", light_name) == 1) {
            turn_off_light(light_name);
        } else if (strcmp(command, "list\n") == 0) {
            list_lights();
        } else if (strcmp(command, "exit\n") == 0) {
            printf("Exiting Smart Home Light Control System.\n");
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }
        clear_input_buffer(); // Clear the buffer after each command
    }

    return 0;
}