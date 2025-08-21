//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIGHTS      10
#define MAX_LIGHT_NAME  32

typedef struct light {
    char name[MAX_LIGHT_NAME];
    int state;  // 0 = off, 1 = on
} light_t;

light_t lights[MAX_LIGHTS];

void init_lights(void)
{
    for (int i = 0; i < MAX_LIGHTS; i++) {
        sprintf(lights[i].name, "light%d", i + 1);
        lights[i].state = 0;
    }
}

void print_lights(void)
{
    for (int i = 0; i < MAX_LIGHTS; i++) {
        printf("%s: %s\n", lights[i].name, lights[i].state ? "on" : "off");
    }
}

void toggle_light(char *name)
{
    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (strcmp(name, lights[i].name) == 0) {
            lights[i].state = !lights[i].state;
            break;
        }
    }
}

int main(void)
{
    init_lights();

    char command[128];
    while (1) {
        printf("> ");
        fgets(command, sizeof(command), stdin);

        if (strcmp(command, "quit\n") == 0) {
            break;
        } else if (strncmp(command, "toggle ", 7) == 0) {
            char name[MAX_LIGHT_NAME];
            sscanf(command, "toggle %s", name);
            toggle_light(name);
        } else {
            printf("Unknown command: %s", command);
        }

        print_lights();
    }

    return 0;
}