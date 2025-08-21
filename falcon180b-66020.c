//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIGHTS 10
#define MAX_COMMANDS 10

typedef struct {
    char name[20];
    int status;
} light_t;

typedef struct {
    char name[20];
    void (*func)(light_t *, int);
} command_t;

light_t lights[MAX_LIGHTS];
command_t commands[MAX_COMMANDS];

void turn_on(light_t *light, int value) {
    printf("Turning on %s\n", light->name);
    light->status = value;
}

void turn_off(light_t *light, int value) {
    printf("Turning off %s\n", light->name);
    light->status = value;
}

void set_brightness(light_t *light, int value) {
    printf("Setting brightness of %s to %d\n", light->name, value);
    light->status = value;
}

void add_light(char *name) {
    int i;
    for (i = 0; i < MAX_LIGHTS; i++) {
        if (lights[i].status == 0) {
            strcpy(lights[i].name, name);
            lights[i].status = 1;
            return;
        }
    }
    printf("Maximum number of lights reached\n");
}

void add_command(char *name, void (*func)(light_t *, int)) {
    int i;
    for (i = 0; i < MAX_COMMANDS; i++) {
        if (commands[i].name[0] == '\0') {
            strcpy(commands[i].name, name);
            commands[i].func = func;
            return;
        }
    }
    printf("Maximum number of commands reached\n");
}

void execute_command(char *command) {
    int i;
    for (i = 0; i < MAX_COMMANDS; i++) {
        if (strcmp(command, commands[i].name) == 0) {
            (*commands[i].func)(&lights[0], 1);
            return;
        }
    }
    printf("Command not found\n");
}

int main() {
    add_light("Living Room");
    add_light("Bedroom");
    add_light("Kitchen");

    add_command("Turn On", turn_on);
    add_command("Turn Off", turn_off);
    add_command("Set Brightness", set_brightness);

    while (1) {
        char command[20];
        printf("Enter command: ");
        scanf("%s", command);
        execute_command(command);
    }

    return 0;
}