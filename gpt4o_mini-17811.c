//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_BUFFER 1024
#define DRONE_IP "192.168.1.1"
#define COMMAND_TIMEOUT 5

enum Command {
    TAKE_OFF,
    LAND,
    MOVE_LEFT,
    MOVE_RIGHT,
    MOVE_FORWARD,
    MOVE_BACKWARD,
    UNKNOWN
};

void log_event(const char *event) {
    FILE *log_file = fopen("drone_log.txt", "a");
    if (log_file == NULL) {
        fprintf(stderr, "Failed to open log file.\n");
        exit(EXIT_FAILURE);
    }
    time_t now = time(NULL);
    fprintf(log_file, "[%s] %s\n", ctime(&now), event);
    fclose(log_file);
}

void send_command(enum Command cmd) {
    char command_str[MAX_BUFFER];

    switch (cmd) {
        case TAKE_OFF:
            strcpy(command_str, "TAKE OFF");
            break;
        case LAND:
            strcpy(command_str, "LAND");
            break;
        case MOVE_LEFT:
            strcpy(command_str, "MOVE LEFT");
            break;
        case MOVE_RIGHT:
            strcpy(command_str, "MOVE RIGHT");
            break;
        case MOVE_FORWARD:
            strcpy(command_str, "MOVE FORWARD");
            break;
        case MOVE_BACKWARD:
            strcpy(command_str, "MOVE BACKWARD");
            break;
        default:
            printf("Unknown command.\n");
            return;
    }

    log_event(command_str);
    printf("Sending command to drone: %s\n", command_str);
    // Simulate sending command to drone (in a real implementation, you would send it over the network)
    sleep(1);  // Simulate the delay for sending the command
    printf("Command sent successfully.\n");
}

void paranoid_mode() {
    printf("Entering paranoid mode...\n");
    printf("All commands will be logged for security reasons.\n");
    while (1) {
        char input[MAX_BUFFER];
        printf("Enter command (takeoff, land, left, right, forward, backward, exit): ");
        fgets(input, MAX_BUFFER, stdin);
        
        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;

        enum Command cmd = UNKNOWN;

        if (strcmp(input, "takeoff") == 0) {
            cmd = TAKE_OFF;
        } else if (strcmp(input, "land") == 0) {
            cmd = LAND;
        } else if (strcmp(input, "left") == 0) {
            cmd = MOVE_LEFT;
        } else if (strcmp(input, "right") == 0) {
            cmd = MOVE_RIGHT;
        } else if (strcmp(input, "forward") == 0) {
            cmd = MOVE_FORWARD;
        } else if (strcmp(input, "backward") == 0) {
            cmd = MOVE_BACKWARD;
        } else if (strcmp(input, "exit") == 0) {
            printf("Exiting paranoid mode.\n");
            break;
        } else {
            printf("Invalid command. Try again.\n");
            continue;
        }

        send_command(cmd);
    }
}

void monitor_for_intruders() {
    printf("Monitoring for intruders...\n");
    // Simulating a secure area; a simple loop that listens for potential threats.
    for (int i = 0; i < 10; i++) {
        // Simulating the detection process with random behavior
        sleep(2);
        if (rand() % 5 == 0) {  // Randomly simulating an intruder detected
            printf("Alert! Intruder detected!\n");
            log_event("Intruder detected! Engaging drone.");
            send_command(TAKE_OFF);
            sleep(3);
            send_command(LAND);
            log_event("Drone landed after intruder alert.");
        } else {
            printf("Area is clear. No intruders detected.\n");
        }
    }
}

int main() {
    srand(time(NULL));
    printf("Drone Remote Control System\n");
    printf("Initializing...\n");

    // Start by entering paranoid mode
    paranoid_mode();

    // Monitor for intruders only while paranoid mode is not running
    monitor_for_intruders();

    printf("Shutting down drone control system.\n");
    return 0;
}