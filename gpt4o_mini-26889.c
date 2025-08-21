//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define MAX_INPUT_LENGTH 100
#define COMMAND_UP "UP"
#define COMMAND_DOWN "DOWN"
#define COMMAND_LEFT "LEFT"
#define COMMAND_RIGHT "RIGHT"
#define COMMAND_LAND "LAND"
#define COMMAND_TAKEOFF "TAKEOFF"
#define COMMAND_QUIT "QUIT"

void clearScreen() {
    printf("\033[H\033[J");
}

int getKeyPress() {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

void displayMenu() {
    printf("Drone Remote Control Menu:\n");
    printf("Press 'W' to %s\n", COMMAND_UP);
    printf("Press 'S' to %s\n", COMMAND_DOWN);
    printf("Press 'A' to %s\n", COMMAND_LEFT);
    printf("Press 'D' to %s\n", COMMAND_RIGHT);
    printf("Press 'T' to %s\n", COMMAND_TAKEOFF);
    printf("Press 'L' to %s\n", COMMAND_LAND);
    printf("Press 'Q' to %s\n", COMMAND_QUIT);
}

void executeCommand(char *command) {
    if (strcmp(command, COMMAND_UP) == 0) {
        printf("Drone is moving %s.\n", COMMAND_UP);
    } else if (strcmp(command, COMMAND_DOWN) == 0) {
        printf("Drone is moving %s.\n", COMMAND_DOWN);
    } else if (strcmp(command, COMMAND_LEFT) == 0) {
        printf("Drone is moving %s.\n", COMMAND_LEFT);
    } else if (strcmp(command, COMMAND_RIGHT) == 0) {
        printf("Drone is moving %s.\n", COMMAND_RIGHT);
    } else if (strcmp(command, COMMAND_LAND) == 0) {
        printf("Drone is landing...\n");
    } else if (strcmp(command, COMMAND_TAKEOFF) == 0) {
        printf("Drone is taking off...\n");
    } else if (strcmp(command, COMMAND_QUIT) == 0) {
        printf("Exiting...\n");
    } else {
        printf("Unknown command: %s\n", command);
    }
}

int main() {
    char input[MAX_INPUT_LENGTH];
    int running = 1;

    clearScreen();
    displayMenu();

    while (running) {
        printf("Enter command: ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        if (strcasecmp(input, "W") == 0) {
            executeCommand(COMMAND_UP);
        } else if (strcasecmp(input, "S") == 0) {
            executeCommand(COMMAND_DOWN);
        } else if (strcasecmp(input, "A") == 0) {
            executeCommand(COMMAND_LEFT);
        } else if (strcasecmp(input, "D") == 0) {
            executeCommand(COMMAND_RIGHT);
        } else if (strcasecmp(input, "T") == 0) {
            executeCommand(COMMAND_TAKEOFF);
        } else if (strcasecmp(input, "L") == 0) {
            executeCommand(COMMAND_LAND);
        } else if (strcasecmp(input, "Q") == 0) {
            executeCommand(COMMAND_QUIT);
            running = 0;
        } else {
            printf("Invalid input. Try again.\n");
        }
    }

    return 0;
}