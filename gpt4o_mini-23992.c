//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <signal.h>

#define MAX_COMMAND_LENGTH 100
#define MAX_HISTORY 10

typedef struct {
    int x;
    int y;
} Position;

Position robot_position = {0, 0}; // Initialize robot's starting position
char* command_history[MAX_HISTORY];
int history_count = 0;

void init_command_history() {
    for (int i = 0; i < MAX_HISTORY; i++) {
        command_history[i] = NULL;
    }
}

void clear_command_history() {
    for (int i = 0; i < MAX_HISTORY; i++) {
        free(command_history[i]);
        command_history[i] = NULL;
    }
}

void record_command(const char* command) {
    if (history_count < MAX_HISTORY) {
        command_history[history_count] = strdup(command);
        history_count++;
    } else {
        free(command_history[0]);
        for (int i = 1; i < MAX_HISTORY; i++) {
            command_history[i - 1] = command_history[i];
        }
        command_history[MAX_HISTORY - 1] = strdup(command);
    }
}

void print_command_history() {
    printf("Command History:\n");
    for (int i = 0; i < history_count; i++) {
        printf("%d: %s\n", i + 1, command_history[i]);
    }
}

void move_robot(const char* direction) {
    if (strcmp(direction, "UP") == 0) {
        robot_position.y++;
    } else if (strcmp(direction, "DOWN") == 0) {
        robot_position.y--;
    } else if (strcmp(direction, "LEFT") == 0) {
        robot_position.x--;
    } else if (strcmp(direction, "RIGHT") == 0) {
        robot_position.x++;
    } else {
        printf("Invalid direction!\n");
        return;
    }
    printf("Robot moved %s to position (%d, %d)\n", direction, robot_position.x, robot_position.y);
}

void print_robot_position() {
    printf("Current Robot Position: (%d, %d)\n", robot_position.x, robot_position.y);
}

void cleanup(int signum) {
    clear_command_history();
    printf("\nExiting program and cleaning up resources...\n");
    exit(0);
}

int main() {
    signal(SIGINT, cleanup);

    char command[MAX_COMMAND_LENGTH];
    init_command_history();

    printf("Welcome to the Robot Movement Control Program!\n");
    printf("You can use the following commands:\n");
    printf("UP, DOWN, LEFT, RIGHT\n");
    printf("Type 'history' to view command history or 'exit' to quit.\n");

    while (1) {
        printf("\nEnter a command: ");
        if (fgets(command, sizeof(command), stdin) == NULL) {
            printf("Error reading input\n");
            continue;
        }

        command[strcspn(command, "\n")] = '\0'; // Remove the newline character

        if (strcmp(command, "exit") == 0) {
            cleanup(0);
        } else if (strcmp(command, "history") == 0) {
            print_command_history();
        } else {
            record_command(command);
            move_robot(command);
        }

        print_robot_position();
    }

    cleanup(0);
    return 0;
}