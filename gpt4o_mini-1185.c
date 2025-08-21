//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>

#define MAX_COMMANDS 10

typedef struct {
    char command[20];
    void (*action)();
} Command;

void takeoff() {
    printf("Drone is taking off...\n");
}

void land() {
    printf("Drone is landing...\n");
}

void move_forward() {
    printf("Drone is moving forward...\n");
}

void move_backward() {
    printf("Drone is moving backward...\n");
}

void move_left() {
    printf("Drone is moving left...\n");
}

void move_right() {
    printf("Drone is moving right...\n");
}

void rotate_left() {
    printf("Drone is rotating left...\n");
}

void rotate_right() {
    printf("Drone is rotating right...\n");
}

void hover() {
    printf("Drone is hovering in place...\n");
}

void emergency_land() {
    printf("Emergency landing initiated!\n");
    // Implement emergency landing sequence here
}

void exit_program() {
    printf("Exiting remote control program...\n");
    exit(0);
}

void print_commands(Command *commands, int num_commands) {
    printf("\nAvailable Commands:\n");
    for (int i = 0; i < num_commands; i++) {
        printf("%s\n", commands[i].command);
    }
}

void signal_handler(int signal) {
    if (signal == SIGINT) {
        printf("\nReceived interrupt signal, exiting...\n");
        exit(0);
    }
}

int main() {
    signal(SIGINT, signal_handler);
    
    Command commands[MAX_COMMANDS] = {
        {"takeoff", takeoff},
        {"land", land},
        {"move_forward", move_forward},
        {"move_backward", move_backward},
        {"move_left", move_left},
        {"move_right", move_right},
        {"rotate_left", rotate_left},
        {"rotate_right", rotate_right},
        {"hover", hover},
        {"emergency_land", emergency_land}
    };

    char input[50];
    
    printf("Welcome to the Drone Remote Control Program!\n");
    
    while (1) {
        print_commands(commands, MAX_COMMANDS);
        printf("Enter a command: ");
        fgets(input, sizeof(input), stdin);
        
        // Remove trailing newline character
        input[strcspn(input, "\n")] = 0;
        
        int command_found = 0;
        
        for (int i = 0; i < MAX_COMMANDS; i++) {
            if (strcmp(commands[i].command, input) == 0) {
                commands[i].action();
                command_found = 1;
                break;
            }
        }
        
        if (!command_found) {
            printf("Unknown command: %s. Please try again.\n", input);
        }
    }

    return 0;
}