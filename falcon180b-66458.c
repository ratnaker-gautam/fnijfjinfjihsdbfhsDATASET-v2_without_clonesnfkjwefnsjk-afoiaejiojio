//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_COMMANDS 50
#define MAX_LENGTH 100

// Struct to hold command and function pointer
typedef struct {
    char *command;
    void (*function)(char *);
} command_t;

// Array of commands
command_t commands[MAX_COMMANDS];
int num_commands = 0;

// Function prototypes
void turn_on_light(char *device);
void turn_off_light(char *device);
void set_temperature(char *device, char *temperature);

int main() {
    // Initialize commands
    commands[num_commands++] = (command_t){"turn on light", turn_on_light};
    commands[num_commands++] = (command_t){"turn off light", turn_off_light};
    commands[num_commands++] = (command_t){"set temperature", set_temperature};

    // Example usage
    char input[MAX_LENGTH];
    while (fgets(input, MAX_LENGTH, stdin)!= NULL) {
        input[strcspn(input, "\n")] = '\0'; // Remove newline character
        for (int i = 0; i < num_commands; i++) {
            if (strcmp(input, commands[i].command) == 0) {
                commands[i].function(input);
                break;
            }
        }
    }

    return 0;
}

void turn_on_light(char *device) {
    printf("Turning on %s\n", device);
}

void turn_off_light(char *device) {
    printf("Turning off %s\n", device);
}

void set_temperature(char *device, char *temperature) {
    printf("Setting temperature of %s to %s\n", device, temperature);
}