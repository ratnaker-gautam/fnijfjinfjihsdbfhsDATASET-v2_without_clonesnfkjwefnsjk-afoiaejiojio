//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>

#define MAX_LIGHTS 10
#define COMMAND_BUFFER 100

typedef enum {
    OFF,
    ON
} State;

typedef struct {
    char name[30];
    State state;
    int brightness; // 0 (off) to 100 (max)
} Light;

Light lights[MAX_LIGHTS];
int light_count = 0;

void add_light(const char *name) {
    if (light_count < MAX_LIGHTS) {
        strcpy(lights[light_count].name, name);
        lights[light_count].state = OFF;
        lights[light_count].brightness = 0;
        light_count++;
        printf("Light '%s' added successfully!\n", name);
    } else {
        printf("Maximum light limit reached!\n");
    }
}

void toggle_light(const char *name) {
    for (int i = 0; i < light_count; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].state = (lights[i].state == OFF) ? ON : OFF;
            printf("Light '%s' turned %s.\n", name, lights[i].state == ON ? "ON" : "OFF");
            return;
        }
    }
    printf("Light '%s' not found!\n", name);
}

void set_brightness(const char *name, int brightness) {
    for (int i = 0; i < light_count; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            if (brightness >= 0 && brightness <= 100) {
                lights[i].brightness = brightness;
                if (brightness > 0) {
                    lights[i].state = ON;
                }
                printf("Brightness of '%s' set to %d%%.\n", name, brightness);
            } else {
                printf("Brightness must be between 0 and 100!\n");
            }
            return;
        }
    }
    printf("Light '%s' not found!\n", name);
}

void list_lights() {
    printf("\n*** Current Lights Status ***\n");
    for (int i = 0; i < light_count; i++) {
        printf("Light: %s | State: %s | Brightness: %d%%\n", 
               lights[i].name, 
               lights[i].state == ON ? "ON" : "OFF", 
               lights[i].brightness);
    }
}

void signal_handler(int signum) {
    printf("\nExiting program. Goodbye!\n");
    exit(0);
}

int main() {
    char command[COMMAND_BUFFER];
    signal(SIGINT, signal_handler); // Handle Ctrl+C

    // Adding default lights
    add_light("Living Room");
    add_light("Bedroom");
    add_light("Kitchen");
    add_light("Hallway");
    
    while (1) {
        printf("\n> Enter command (add, toggle, brightness, list, exit): ");
        fgets(command, COMMAND_BUFFER, stdin);
        command[strcspn(command, "\n")] = 0; // Remove trailing newline

        if (strncmp(command, "add ", 4) == 0) {
            add_light(command + 4);
        } else if (strncmp(command, "toggle ", 7) == 0) {
            toggle_light(command + 7);
        } else if (strncmp(command, "brightness ", 11) == 0) {
            char *light_name = strtok(command + 11, " ");
            int brightness = atoi(strtok(NULL, " "));
            set_brightness(light_name, brightness);
        } else if (strcmp(command, "list") == 0) {
            list_lights();
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting program. Goodbye!\n");
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }

        sleep(1); // Small delay for better UX
    }

    return 0;
}