//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_LIGHTS 10
#define COMMAND_LEN 100

typedef struct {
    int id;
    char name[50];
    int is_on;
    int brightness; // Range from 0 to 100
} SmartLight;

SmartLight lights[MAX_LIGHTS];
int light_count = 0;

void initialize_lights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        lights[i].id = i;
        sprintf(lights[i].name, "Light %d", i + 1);
        lights[i].is_on = 0;
        lights[i].brightness = 0;
    }
    light_count = MAX_LIGHTS;
}

void turn_on_light(int id) {
    if (id >= 0 && id < light_count) {
        lights[id].is_on = 1;
        lights[id].brightness = 100; // Set to full brightness as default
        printf("%s is now ON at brightness %d%%\n", lights[id].name, lights[id].brightness);
    } else {
        printf("Invalid light ID!\n");
    }
}

void turn_off_light(int id) {
    if (id >= 0 && id < light_count) {
        lights[id].is_on = 0;
        lights[id].brightness = 0; // Set brightness to zero
        printf("%s is now OFF\n", lights[id].name);
    } else {
        printf("Invalid light ID!\n");
    }
}

void set_brightness(int id, int brightness) {
    if (id >= 0 && id < light_count) {
        if (brightness >= 0 && brightness <= 100) {
            lights[id].brightness = brightness;
            if (lights[id].is_on) {
                printf("%s brightness set to %d%%\n", lights[id].name, lights[id].brightness);
            } else {
                printf("%s is OFF! Can't set brightness!\n", lights[id].name);
            }
        } else {
            printf("Invalid brightness level! Please use a value between 0 and 100.\n");
        }
    } else {
        printf("Invalid light ID!\n");
    }
}

void list_lights() {
    printf("----------- Smart Lights Status -----------\n");
    for (int i = 0; i < light_count; i++) {
        printf("%s: %s, Brightness: %d%%\n", lights[i].name, lights[i].is_on ? "ON" : "OFF", lights[i].brightness);
    }
    printf("------------------------------------------\n");
}

void execute_command(const char *command) {
    char action[20];
    int id;
    int brightness;

    int matched = sscanf(command, "%s %d %d", action, &id, &brightness);
    
    if (strcmp(action, "turn_on") == 0 && matched == 2) {
        turn_on_light(id);
    } else if (strcmp(action, "turn_off") == 0 && matched == 2) {
        turn_off_light(id);
    } else if (strcmp(action, "set_brightness") == 0 && matched == 3) {
        set_brightness(id, brightness);
    } else if (strcmp(action, "list") == 0 && matched == 1) {
        list_lights();
    } else {
        printf("Unknown command or invalid arguments! Please try again.\n");
    }
}

int main() {
    char command[COMMAND_LEN];

    printf("Welcome to the Smart Home Light Control!\n");
    initialize_lights();
    
    while (1) {
        printf("Enter command (turn_on <id>, turn_off <id>, set_brightness <id> <level>, list, exit): ");
        fgets(command, COMMAND_LEN, stdin);
        command[strcspn(command, "\n")] = 0; // Remove trailing newline

        if (strcmp(command, "exit") == 0) {
            printf("Exiting Smart Home Light Control. Goodbye!\n");
            break;
        }

        execute_command(command);
    }

    return 0;
}