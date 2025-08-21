//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <termios.h>
#include <fcntl.h>
#include <errno.h>

#define BUFFER_SIZE 256
#define COMMAND_COUNT 5

typedef struct {
    char command[BUFFER_SIZE];
} DroneCommand;

DroneCommand commands[COMMAND_COUNT] = {
    {"takeoff"},
    {"land"},
    {"forward"},
    {"backward"},
    {"hover"}
};

void print_menu() {
    printf("Drone Remote Control\n");
    printf("=====================\n");
    printf("Available commands:\n");
    for (int i = 0; i < COMMAND_COUNT; i++) {
        printf("%d. %s\n", i + 1, commands[i].command);
    }
    printf("Enter command number (1-%d) or 'q' to quit: ", COMMAND_COUNT);
}

void send_command(const char *command) {
    printf("Sending command: %s\n", command);
    // Simulate sending the command to the drone
    // In an actual program, this would involve UART or network communication
}

int is_valid_number(const char *input) {
    if (strcmp(input, "q") == 0) {
        return 1;
    }
    for (int i = 0; input[i] != '\0'; i++) {
        if (input[i] < '1' || input[i] > '0' + COMMAND_COUNT) {
            return 0;
        }
    }
    return 1;
}

int get_command_number() {
    char input[BUFFER_SIZE];
    printf("Command input: ");
    
    if (!fgets(input, sizeof(input), stdin)) {
        perror("Error reading input");
        exit(EXIT_FAILURE);
    }
    
    input[strcspn(input, "\n")] = 0; // Remove trailing newline

    if (!is_valid_number(input)) {
        fprintf(stderr, "Invalid command! Please enter a number between 1 and %d, or 'q' to quit.\n", COMMAND_COUNT);
        return -1;
    }

    return strcmp(input, "q") == 0 ? -1 : atoi(input) - 1;
}

int main() {
    while (1) {
        print_menu();
        int command_index = get_command_number();

        if (command_index == -1) {
            printf("Exiting the program.\n");
            break;
        }

        send_command(commands[command_index].command);
    }
    
    return 0;
}