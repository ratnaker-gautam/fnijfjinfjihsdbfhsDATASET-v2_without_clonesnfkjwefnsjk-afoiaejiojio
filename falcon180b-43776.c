//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMAND_LENGTH 80
#define MAX_NUM_LIGHTS 10
#define MAX_LIGHT_NAME_LENGTH 20
#define MAX_LIGHT_VALUE_LENGTH 10

typedef struct {
    char name[MAX_LIGHT_NAME_LENGTH];
    char value[MAX_LIGHT_VALUE_LENGTH];
} Light;

int num_lights = 0;
Light lights[MAX_NUM_LIGHTS];

void add_light(char* name, char* value) {
    if (num_lights >= MAX_NUM_LIGHTS) {
        printf("Error: Maximum number of lights reached.\n");
        return;
    }
    strcpy(lights[num_lights].name, name);
    strcpy(lights[num_lights].value, value);
    num_lights++;
}

void remove_light(char* name) {
    int i;
    for (i = 0; i < num_lights; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            num_lights--;
            lights[i] = lights[num_lights];
            break;
        }
    }
}

void print_lights() {
    printf("Lights:\n");
    int i;
    for (i = 0; i < num_lights; i++) {
        printf("%s = %s\n", lights[i].name, lights[i].value);
    }
}

int main() {
    char command[MAX_COMMAND_LENGTH];
    while (1) {
        printf("Enter command: ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        if (strcmp(command, "exit") == 0) {
            break;
        }
        char* token = strtok(command, " ");
        if (token == NULL) {
            continue;
        }
        if (strcmp(token, "add") == 0) {
            char* name = strtok(NULL, " ");
            char* value = strtok(NULL, " ");
            if (name == NULL || value == NULL) {
                printf("Error: Invalid command.\n");
            } else {
                add_light(name, value);
            }
        } else if (strcmp(token, "remove") == 0) {
            char* name = strtok(NULL, " ");
            if (name == NULL) {
                printf("Error: Invalid command.\n");
            } else {
                remove_light(name);
            }
        } else if (strcmp(token, "list") == 0) {
            print_lights();
        } else {
            printf("Error: Invalid command.\n");
        }
    }
    return 0;
}