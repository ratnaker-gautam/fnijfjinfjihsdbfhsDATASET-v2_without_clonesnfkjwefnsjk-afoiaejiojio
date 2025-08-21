//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMANDS 10
#define MAX_COMMAND_LENGTH 20

struct command {
    char *name;
    void (*func)(void);
};

void turn_on_lights(void) {
    printf("Turning on the lights\n");
}

void turn_off_lights(void) {
    printf("Turning off the lights\n");
}

void lock_doors(void) {
    printf("Locking the doors\n");
}

void unlock_doors(void) {
    printf("Unlocking the doors\n");
}

void arm_security_system(void) {
    printf("Arming the security system\n");
}

void disarm_security_system(void) {
    printf("Disarming the security system\n");
}

int main(void) {
    struct command commands[MAX_COMMANDS] = {
        {"turn_on_lights", turn_on_lights},
        {"turn_off_lights", turn_off_lights},
        {"lock_doors", lock_doors},
        {"unlock_doors", unlock_doors},
        {"arm_security_system", arm_security_system},
        {"disarm_security_system", disarm_security_system}
    };

    int num_commands = sizeof(commands) / sizeof(commands[0]);

    char input[MAX_COMMAND_LENGTH];
    while (1) {
        printf("Enter a command: ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        int i;
        for (i = 0; i < num_commands; i++) {
            if (strcmp(input, commands[i].name) == 0) {
                (*commands[i].func)();
                break;
            }
        }

        if (i == num_commands) {
            printf("Invalid command\n");
        }
    }

    return 0;
}