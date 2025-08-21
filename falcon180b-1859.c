//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMANDS 100

// Define command structure
typedef struct {
    char *name;
    void (*function)(void);
} command_t;

// Drone commands
void takeoff(void) {
    printf("Drone takes off!\n");
}

void land(void) {
    printf("Drone lands safely.\n");
}

void forward(int speed) {
    printf("Drone moves forward at %d meters per second.\n", speed);
}

void backward(int speed) {
    printf("Drone moves backward at %d meters per second.\n", speed);
}

void left(int speed) {
    printf("Drone turns left at %d degrees per second.\n", speed);
}

void right(int speed) {
    printf("Drone turns right at %d degrees per second.\n", speed);
}

// Initialize command list
command_t commands[MAX_COMMANDS];
int num_commands = 0;

// Add a command to the list
void add_command(char *name, void (*function)(void)) {
    if (num_commands >= MAX_COMMANDS) {
        printf("Error: Command list is full.\n");
        return;
    }

    commands[num_commands].name = strdup(name);
    commands[num_commands].function = function;
    num_commands++;
}

// Execute a command by name
void execute_command(char *name) {
    int i;

    for (i = 0; i < num_commands; i++) {
        if (strcmp(commands[i].name, name) == 0) {
            commands[i].function();
            return;
        }
    }

    printf("Error: Unknown command '%s'.\n", name);
}

// Parse and execute commands from standard input
void process_commands(void) {
    char line[1024];

    while (fgets(line, sizeof(line), stdin)!= NULL) {
        char *command = strtok(line, " ");

        if (command == NULL) {
            continue;
        }

        execute_command(command);
    }
}

int main(void) {
    // Initialize command list
    add_command("takeoff", takeoff);
    add_command("land", land);
    add_command("forward", forward);
    add_command("backward", backward);
    add_command("left", left);
    add_command("right", right);

    // Process commands from standard input
    process_commands();

    return 0;
}