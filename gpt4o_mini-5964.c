//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <signal.h>
#include <errno.h>
#include <termios.h>

#define CMD_LAND "land"
#define CMD_take_off "takeoff"
#define CMD_LEFT "left"
#define CMD_RIGHT "right"
#define CMD_UP "up"
#define CMD_DOWN "down"
#define CMD_FORWARD "forward"
#define CMD_BACKWARD "backward"
#define CMD_EXIT "exit"

void signal_handler(int signal) {
    if (signal == SIGINT) {
        printf("\nExiting Drone Control...\n");
        exit(0);
    }
}

void init_terminal() {
    struct termios newt;
    tcgetattr(STDIN_FILENO, &newt);
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
}

void reset_terminal() {
    struct termios newt;
    tcgetattr(STDIN_FILENO, &newt);
    newt.c_lflag |= (ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
}

void drone_command(char *command) {
    if (strncmp(command, CMD_LAND, sizeof(CMD_LAND)) == 0) {
        printf("Command: Landing Drone...\n");
    } else if (strncmp(command, CMD_take_off, sizeof(CMD_take_off)) == 0) {
        printf("Command: Taking Off Drone...\n");
    } else if (strncmp(command, CMD_LEFT, sizeof(CMD_LEFT)) == 0) {
        printf("Command: Moving Left...\n");
    } else if (strncmp(command, CMD_RIGHT, sizeof(CMD_RIGHT)) == 0) {
        printf("Command: Moving Right...\n");
    } else if (strncmp(command, CMD_UP, sizeof(CMD_UP)) == 0) {
        printf("Command: Ascending...\n");
    } else if (strncmp(command, CMD_DOWN, sizeof(CMD_DOWN)) == 0) {
        printf("Command: Descending...\n");
    } else if (strncmp(command, CMD_FORWARD, sizeof(CMD_FORWARD)) == 0) {
        printf("Command: Moving Forward...\n");
    } else if (strncmp(command, CMD_BACKWARD, sizeof(CMD_BACKWARD)) == 0) {
        printf("Command: Moving Backward...\n");
    } else if (strncmp(command, CMD_EXIT, sizeof(CMD_EXIT)) == 0) {
        printf("Exiting Drone Control...\n");
        exit(0);
    } else {
        printf("Unknown Command: %s\n", command);
    }
}

int main() {
    char command[20];
    signal(SIGINT, signal_handler);
    init_terminal();

    printf("=== Drone Remote Control ===\n");
    printf("Commands: takeoff, land, left, right, up, down, forward, backward, exit\n");
    
    while (1) {
        printf("Enter Command: ");
        fflush(stdout);
    
        if (fgets(command, sizeof(command), stdin) != NULL) {
            command[strcspn(command, "\n")] = 0; // Remove newline
            drone_command(command);
        } else {
            perror("Error reading command");
        }
        
        usleep(100000); // Small sleep to simulate processing
    }
    
    reset_terminal(); // Reset terminal in case of clean exit
    return 0;
}