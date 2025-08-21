//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_COMMANDS 100
#define MAX_LENGTH 100

typedef struct {
    char name[MAX_LENGTH];
    void (*function)(void);
} command_t;

void turn_on_light(void) {
    printf("Turning on light...\n");
}

void turn_off_light(void) {
    printf("Turning off light...\n");
}

void set_temperature(void) {
    printf("Setting temperature...\n");
}

void lock_door(void) {
    printf("Locking door...\n");
}

void unlock_door(void) {
    printf("Unlocking door...\n");
}

int main() {
    int num_commands = 0;
    command_t commands[MAX_COMMANDS];

    strcpy(commands[num_commands].name, "turn on light");
    commands[num_commands].function = turn_on_light;
    num_commands++;

    strcpy(commands[num_commands].name, "turn off light");
    commands[num_commands].function = turn_off_light;
    num_commands++;

    strcpy(commands[num_commands].name, "set temperature");
    commands[num_commands].function = set_temperature;
    num_commands++;

    strcpy(commands[num_commands].name, "lock door");
    commands[num_commands].function = lock_door;
    num_commands++;

    strcpy(commands[num_commands].name, "unlock door");
    commands[num_commands].function = unlock_door;
    num_commands++;

    while (1) {
        printf("Enter command: ");
        char input[MAX_LENGTH];
        fgets(input, MAX_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';

        for (int i = 0; i < num_commands; i++) {
            if (strcmp(input, commands[i].name) == 0) {
                commands[i].function();
            }
        }
    }

    return 0;
}