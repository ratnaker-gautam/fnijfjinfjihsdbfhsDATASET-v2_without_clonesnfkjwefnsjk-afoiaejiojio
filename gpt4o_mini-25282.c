//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>

#define GRID_SIZE 10
#define MAX_COMMAND_LENGTH 10

typedef struct {
    int x;
    int y;
} Position;

typedef enum {
    UP,
    DOWN,
    LEFT,
    RIGHT,
    HELP,
    EXIT,
    INVALID
} Command;

void printGrid(Position robotPos);
Command parseCommand(char *input);
void executeCommand(Position *robotPos, Command command);
void printHelp();
bool isMoveValid(Position robotPos, Command command);

int main() {
    Position robotPos = {0, 0};
    char commandInput[MAX_COMMAND_LENGTH];

    while (true) {
        printGrid(robotPos);
        printf("Enter command (up, down, left, right, help, exit): ");
        fgets(commandInput, MAX_COMMAND_LENGTH, stdin);
        commandInput[strcspn(commandInput, "\n")] = 0; // Remove newline character

        Command command = parseCommand(commandInput);
        
        if (command == EXIT) {
            printf("Exiting...\n");
            break;
        }

        if (command == HELP) {
            printHelp();
        } else if (command == INVALID) {
            printf("Invalid command. Type 'help' for a list of commands.\n");
        } else {
            executeCommand(&robotPos, command);
        }
        
        usleep(500000); // Sleep for 0.5 seconds
    }

    return 0;
}

void printGrid(Position robotPos) {
    printf("\nCurrent Position: (%d, %d)\n", robotPos.x, robotPos.y);
    printf("Grid:\n");
    for (int y = GRID_SIZE - 1; y >= 0; y--) {
        for (int x = 0; x < GRID_SIZE; x++) {
            if (robotPos.x == x && robotPos.y == y) {
                printf("[R] ");
            } else {
                printf("[ ] ");
            }
        }
        printf("\n");
    }
}

Command parseCommand(char *input) {
    if (strcmp(input, "up") == 0) {
        return UP;
    } else if (strcmp(input, "down") == 0) {
        return DOWN;
    } else if (strcmp(input, "left") == 0) {
        return LEFT;
    } else if (strcmp(input, "right") == 0) {
        return RIGHT;
    } else if (strcmp(input, "help") == 0) {
        return HELP;
    } else if (strcmp(input, "exit") == 0) {
        return EXIT;
    } else {
        return INVALID;
    }
}

void executeCommand(Position *robotPos, Command command) {
    if (isMoveValid(*robotPos, command)) {
        switch (command) {
            case UP:
                robotPos->y++;
                break;
            case DOWN:
                robotPos->y--;
                break;
            case LEFT:
                robotPos->x--;
                break;
            case RIGHT:
                robotPos->x++;
                break;
            default:
                break;
        }
    } else {
        printf("Move out of bounds! Try a different command.\n");
    }
}

bool isMoveValid(Position robotPos, Command command) {
    switch (command) {
        case UP:
            return robotPos.y < GRID_SIZE - 1;
        case DOWN:
            return robotPos.y > 0;
        case LEFT:
            return robotPos.x > 0;
        case RIGHT:
            return robotPos.x < GRID_SIZE - 1;
        default:
            return false;
    }
}

void printHelp() {
    printf("\nAvailable commands:\n");
    printf("  up    - Move the robot up\n");
    printf("  down  - Move the robot down\n");
    printf("  left  - Move the robot left\n");
    printf("  right - Move the robot right\n");
    printf("  help  - Show this help message\n");
    printf("  exit  - Exit the program\n");
}