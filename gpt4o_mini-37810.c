//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdbool.h>

#define MAX_LIGHTS 10
#define LIGHT_NAME_LEN 50

typedef struct {
    char name[LIGHT_NAME_LEN];
    bool is_on;
} Light;

Light lights[MAX_LIGHTS];
int light_count = 0;

void initialize_lights() {
    strcpy(lights[0].name, "Living Room");
    lights[0].is_on = false;
    strcpy(lights[1].name, "Kitchen");
    lights[1].is_on = false;
    strcpy(lights[2].name, "Bedroom");
    lights[2].is_on = false;
    light_count = 3;
}

void toggle_light(int id) {
    if (id < 0 || id >= light_count) {
        printf("Invalid light ID!\n");
        return;
    }
    
    lights[id].is_on = !lights[id].is_on;
    printf("The light in the %s is now %s.\n", lights[id].name, lights[id].is_on ? "ON" : "OFF");
}

void list_lights() {
    printf("Available lights:\n");
    for (int i = 0; i < light_count; i++) {
        printf("%d: %s - %s\n", i, lights[i].name, lights[i].is_on ? "ON" : "OFF");
    }
}

void command_lights(const char* command) {
    if (strncmp(command, "toggle", 6) == 0) {
        int id = atoi(command + 7);
        toggle_light(id);
    } else if (strcmp(command, "list") == 0) {
        list_lights();
    } else {
        printf("Unknown command: %s\n", command);
    }
}

void run() {
    char command[100];
    printf("Welcome to the Smart Home Light Control System!\n");
    printf("You can use commands: 'list', 'toggle [index]', or 'exit'.\n");
    
    while (true) {
        printf("Enter command: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove new line character
        
        if (strcmp(command, "exit") == 0) {
            break;
        }
        
        command_lights(command);
    }

    printf("Exiting Smart Home Light Control System. Goodbye!\n");
}

int main() {
    initialize_lights();
    run();
    return 0;
}