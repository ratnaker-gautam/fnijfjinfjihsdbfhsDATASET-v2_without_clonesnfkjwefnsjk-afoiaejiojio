//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_LIGHTS 10

typedef struct {
    int id;
    char name[30];
    int brightness; // from 0 to 100
    int status; // 0: OFF, 1: ON
} Light;

Light lights[MAX_LIGHTS];
int light_count = 0;

void add_light(const char* name) {
    if (light_count >= MAX_LIGHTS) {
        printf("Maximum number of lights reached!\n");
        return;
    }
    
    lights[light_count].id = light_count + 1;
    strncpy(lights[light_count].name, name, sizeof(lights[light_count].name) - 1);
    lights[light_count].brightness = 0; // Initially off
    lights[light_count].status = 0; // Status OFF
    light_count++;
    printf("Light '%s' added successfully! 🎉\n", name);
}

void toggle_light(int id) {
    if (id < 1 || id > light_count) {
        printf("Invalid light ID!\n");
        return;
    }
    
    Light *light = &lights[id - 1];
    light->status = !light->status;
    if (light->status) {
        printf("Light '%s' is now ON! 💡\n", light->name);
    } else {
        printf("Light '%s' is now OFF! 🌑\n", light->name);
    }
}

void adjust_brightness(int id, int brightness) {
    if (id < 1 || id > light_count) {
        printf("Invalid light ID!\n");
        return;
    }
    
    Light *light = &lights[id - 1];
    if (brightness < 0 || brightness > 100) {
        printf("Brightness should be between 0 and 100!\n");
        return;
    }
    
    light->brightness = brightness;
    printf("Brightness of '%s' set to %d%%! 🌟\n", light->name, brightness);
}

void list_lights() {
    printf("Current lights in the system:\n");
    for (int i = 0; i < light_count; i++) {
        Light light = lights[i];
        printf("ID: %d, Name: %s, Brightness: %d%%, Status: %s\n", 
               light.id, light.name, light.brightness, 
               light.status ? "ON" : "OFF");
    }
}

void command_loop() {
    char command[100];
    printf("Welcome to the Smart Home Light Control! 💡✨\n");

    while (1) {
        printf("Enter a command (add, toggle, brightness, list, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // remove newline

        if (strcmp(command, "exit") == 0) {
            printf("Exiting Smart Home Light Control. Goodbye! 👋\n");
            break;
        } 
        else if (strncmp(command, "add ", 4) == 0) {
            add_light(command + 4);
        } 
        else if (strncmp(command, "toggle ", 7) == 0) {
            int id = atoi(command + 7);
            toggle_light(id);
        } 
        else if (strncmp(command, "brightness ", 11) == 0) {
            int id, brightness;
            sscanf(command + 11, "%d %d", &id, &brightness);
            adjust_brightness(id, brightness);
        } 
        else if (strcmp(command, "list") == 0) {
            list_lights();
        } 
        else {
            printf("Unknown command. Please try again! ❓\n");
        }
    }
}

int main() {
    command_loop();
    return 0;
}