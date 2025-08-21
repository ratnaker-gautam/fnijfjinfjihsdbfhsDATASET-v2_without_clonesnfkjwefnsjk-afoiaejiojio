//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LIGHTS 10
#define MAX_LIGHT_LEVELS 10
#define MIN_LIGHT_LEVEL 0
#define MAX_LIGHT_LEVEL 100

typedef struct {
    char name[50];
    int level;
} light_t;

light_t lights[MAX_LIGHTS];
int num_lights = 0;

void add_light(char* name) {
    if (num_lights >= MAX_LIGHTS) {
        printf("Error: Too many lights!\n");
        return;
    }
    strcpy(lights[num_lights].name, name);
    lights[num_lights].level = MIN_LIGHT_LEVEL;
    num_lights++;
}

void set_light_level(char* name, int level) {
    int i;
    for (i = 0; i < num_lights; i++) {
        if (strcmp(lights[i].name, name) == 0) {
            lights[i].level = level;
            printf("Light '%s' set to %d\n", name, level);
            return;
        }
    }
    printf("Error: Light '%s' not found!\n", name);
}

void print_lights() {
    int i;
    printf("Lights:\n");
    for (i = 0; i < num_lights; i++) {
        printf("%s: %d\n", lights[i].name, lights[i].level);
    }
}

int main() {
    char input[100];
    while (1) {
        printf("Enter command: ");
        fgets(input, 100, stdin);
        if (strcmp(input, "exit") == 0) {
            break;
        } else if (strcmp(input, "add_light") == 0) {
            char name[50];
            printf("Enter light name: ");
            fgets(name, 50, stdin);
            add_light(name);
        } else if (strcmp(input, "set_light_level") == 0) {
            char name[50];
            int level;
            printf("Enter light name: ");
            fgets(name, 50, stdin);
            printf("Enter light level (0-100): ");
            scanf("%d", &level);
            set_light_level(name, level);
        } else if (strcmp(input, "print_lights") == 0) {
            print_lights();
        } else {
            printf("Invalid command!\n");
        }
    }
    return 0;
}