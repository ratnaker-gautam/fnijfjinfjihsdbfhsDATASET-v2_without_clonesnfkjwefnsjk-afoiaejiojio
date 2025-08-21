//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_COMMAND_LENGTH 100
#define MAX_LOGS 50

typedef struct {
    char command[MAX_COMMAND_LENGTH];
    time_t timestamp;
} CommandLog;

CommandLog logs[MAX_LOGS];
int log_index = 0;

void log_command(const char *command) {
    if (log_index < MAX_LOGS) {
        strncpy(logs[log_index].command, command, MAX_COMMAND_LENGTH);
        logs[log_index].timestamp = time(NULL);
        log_index++;
    } else {
        printf("Log is full, unable to log more commands.\n");
    }
}

void display_logs() {
    printf("Command Logs:\n");
    for (int i = 0; i < log_index; i++) {
        printf("%d: %s at %s", i + 1, logs[i].command, ctime(&logs[i].timestamp));
    }
}

void take_off() {
    printf("Drone is taking off...\n");
    log_command("Take off initiated");
    // Place your drone takeoff logic here
}

void land() {
    printf("Drone is landing...\n");
    log_command("Landing initiated");
    // Place your drone landing logic here
}

void move_forward(float distance) {
    printf("Drone is moving forward %.2f meters...\n", distance);
    log_command("Moved forward");
    // Place your drone forward movement logic here
}

void move_backward(float distance) {
    printf("Drone is moving backward %.2f meters...\n", distance);
    log_command("Moved backward");
    // Place your drone backward movement logic here
}

void turn_left(float angle) {
    printf("Drone is turning left %.2f degrees...\n", angle);
    log_command("Turned left");
    // Place your drone turning left logic here
}

void turn_right(float angle) {
    printf("Drone is turning right %.2f degrees...\n", angle);
    log_command("Turned right");
    // Place your drone turning right logic here
}

void hover(float duration) {
    printf("Drone is hovering for %.2f seconds...\n", duration);
    log_command("Hovering");
    sleep((int)duration); // Simulate hovering
}

void show_help() {
    printf("Available commands:\n");
    printf("1. take_off\n");
    printf("2. land\n");
    printf("3. move_forward <distance>\n");
    printf("4. move_backward <distance>\n");
    printf("5. turn_left <angle>\n");
    printf("6. turn_right <angle>\n");
    printf("7. hover <duration>\n");
    printf("8. logs\n");
    printf("9. exit\n");
}

int main() {
    char command[MAX_COMMAND_LENGTH];

    printf("Welcome to the Drone Remote Control System!\n");
    show_help();

    while (1) {
        printf("Enter a command: ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        command[strcspn(command, "\n")] = '\0';  // Remove trailing newline

        if (strncmp(command, "take_off", 8) == 0) {
            take_off();
        } else if (strncmp(command, "land", 4) == 0) {
            land();
        } else if (strncmp(command, "move_forward", 12) == 0) {
            float distance = atof(command + 13);
            move_forward(distance);
        } else if (strncmp(command, "move_backward", 13) == 0) {
            float distance = atof(command + 14);
            move_backward(distance);
        } else if (strncmp(command, "turn_left", 9) == 0) {
            float angle = atof(command + 10);
            turn_left(angle);
        } else if (strncmp(command, "turn_right", 10) == 0) {
            float angle = atof(command + 11);
            turn_right(angle);
        } else if (strncmp(command, "hover", 5) == 0) {
            float duration = atof(command + 6);
            hover(duration);
        } else if (strncmp(command, "logs", 4) == 0) {
            display_logs();
        } else if (strncmp(command, "exit", 4) == 0) {
            printf("Exiting Drone Control System. Fly safe!\n");
            break;
        } else {
            printf("Unknown command! Please try again.\n");
            show_help();
        }
    }

    return 0;
}