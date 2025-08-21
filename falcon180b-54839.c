//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMANDS 10
#define MAX_COMMAND_LENGTH 50

typedef struct {
    char command[MAX_COMMAND_LENGTH];
    void (*function)(void);
} command_t;

void turn_on_lights(void) {
    printf("Turning on the lights.\n");
}

void turn_off_lights(void) {
    printf("Turning off the lights.\n");
}

void set_temperature(void) {
    printf("Setting the temperature.\n");
}

void lock_doors(void) {
    printf("Locking the doors.\n");
}

void unlock_doors(void) {
    printf("Unlocking the doors.\n");
}

int main(void) {
    command_t commands[MAX_COMMANDS] = {
        {"turn on lights", turn_on_lights},
        {"turn off lights", turn_off_lights},
        {"set temperature", set_temperature},
        {"lock doors", lock_doors},
        {"unlock doors", unlock_doors}
    };

    char input[MAX_COMMAND_LENGTH];
    while (1) {
        printf("Enter a command: ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        for (int i = 0; i < MAX_COMMANDS; i++) {
            if (strcmp(input, commands[i].command) == 0) {
                commands[i].function();
                break;
            }
        }
    }

    return 0;
}