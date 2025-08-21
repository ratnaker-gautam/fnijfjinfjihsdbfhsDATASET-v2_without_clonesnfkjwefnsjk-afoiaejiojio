//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_LIGHTS 10
#define COMMAND_SIZE 30

typedef struct {
    int id;
    char name[20];
    int is_on;
    int brightness;
} SmartLight;

SmartLight lights[MAX_LIGHTS];
int light_count = 0;

void init_lights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        lights[i].id = i + 1;
        snprintf(lights[i].name, sizeof(lights[i].name), "Light%d", i + 1);
        lights[i].is_on = 0;          // Initially off
        lights[i].brightness = 0;     // Initial brightness is 0
    }
    light_count = MAX_LIGHTS;
}

void add_light(const char *name) {
    if (light_count < MAX_LIGHTS) {
        snprintf(lights[light_count].name, sizeof(lights[light_count].name), "%s", name);
        lights[light_count].id = light_count + 1;
        lights[light_count].is_on = 0;
        lights[light_count].brightness = 0;
        light_count++;
        printf("Added %s successfully.\n", name);
    } else {
        printf("Cannot add more lights, maximum reached.\n");
    }
}

void toggle_light(int id) {
    if (id < 1 || id > light_count) {
        printf("Invalid light ID.\n");
        return;
    }
    lights[id - 1].is_on = !lights[id - 1].is_on;
    printf("%s has been turned %s.\n", lights[id - 1].name, lights[id - 1].is_on ? "ON" : "OFF");
}

void set_brightness(int id, int level) {
    if (id < 1 || id > light_count) {
        printf("Invalid light ID.\n");
        return;
    }
    if (level < 0 || level > 100) {
        printf("Brightness level must be between 0 and 100.\n");
        return;
    }
    lights[id - 1].brightness = level;
    printf("Brightness of %s set to %d%%.\n", lights[id - 1].name, level);
}

void show_status() {
    printf("Current Status of Smart Lights:\n");
    for (int i = 0; i < light_count; i++) {
        printf("ID: %d, Name: %s, Status: %s, Brightness: %d%%\n", 
               lights[i].id, 
               lights[i].name, 
               lights[i].is_on ? "ON" : "OFF", 
               lights[i].brightness);
    }
}

void process_command(const char *command) {
    char cmd[COMMAND_SIZE];
    int id, level;
    sscanf(command, "%s", cmd);
    
    if (strcmp(cmd, "toggle") == 0) {
        sscanf(command + strlen(cmd), "%d", &id);
        toggle_light(id);
    } else if (strcmp(cmd, "brightness") == 0) {
        sscanf(command + strlen(cmd), "%d %d", &id, &level);
        set_brightness(id, level);
    } else if (strcmp(cmd, "status") == 0) {
        show_status();
    } else if (strcmp(cmd, "add") == 0) {
        char name[20];
        sscanf(command + strlen(cmd) + 1, "%s", name);
        add_light(name);
    } else {
        printf("Unknown command. Available commands: toggle, brightness, status, add.\n");
    }
}

int main() {
    char command[COMMAND_SIZE];

    init_lights();

    printf("Welcome to the Smart Home Light Control System!\n");
    printf("Available commands: toggle <id>, brightness <id> <level>, status, add <name>\n");

    while (1) {
        printf("> ");
        if (fgets(command, sizeof(command), stdin) == NULL) {
            fprintf(stderr, "Error reading command.\n");
            continue;
        }
        command[strcspn(command, "\n")] = 0; // Remove newline character
        process_command(command);
        fflush(stdout); // Ensure output is printed
    }
    
    return 0;
}