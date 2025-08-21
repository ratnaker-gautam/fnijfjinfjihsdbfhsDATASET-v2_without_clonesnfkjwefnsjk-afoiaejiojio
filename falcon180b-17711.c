//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMANDS 20
#define MAX_PARAMS 10

typedef struct {
    char *command;
    void (*func)(char **);
} command_t;

void turn_on_light(char **params) {
    printf("Turning on the light\n");
}

void turn_off_light(char **params) {
    printf("Turning off the light\n");
}

void set_temperature(char **params) {
    int temperature;
    sscanf(params[1], "%d", &temperature);
    printf("Setting temperature to %d\n", temperature);
}

command_t commands[MAX_COMMANDS] = {
    {"turn_on_light", turn_on_light},
    {"turn_off_light", turn_off_light},
    {"set_temperature", set_temperature}
};

int main() {
    char input[100];
    char *token;
    int i;

    printf("Smart Home Automation System\n");

    while(1) {
        printf("Enter a command: ");
        fgets(input, sizeof(input), stdin);

        token = strtok(input, " ");
        if(token == NULL) {
            continue;
        }

        for(i=0; i<MAX_COMMANDS; i++) {
            if(strcmp(token, commands[i].command) == 0) {
                commands[i].func(strtok(NULL, " "));
                break;
            }
        }
    }

    return 0;
}