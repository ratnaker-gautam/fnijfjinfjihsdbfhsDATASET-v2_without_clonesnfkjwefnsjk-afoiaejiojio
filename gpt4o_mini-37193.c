//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <pthread.h>
#include <signal.h>
#include <termios.h>
#include <fcntl.h>

#define BUFFER_SIZE 256

// Global variables
volatile sig_atomic_t running = 1;

// Function to handle signals
void signal_handler(int sig) {
    running = 0;
}

// Terminal input settings
void set_terminal_mode(struct termios *old) {
    struct termios new;
    tcgetattr(STDIN_FILENO, old);
    new = *old;
    new.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &new);
}

void reset_terminal_mode(struct termios *old) {
    tcsetattr(STDIN_FILENO, TCSANOW, old);
}

// Thread function to control the drone
void *drone_control(void *arg) {
    char command[BUFFER_SIZE];
    while (running) {
        printf("Enter drone command (takeoff, land, forward, backward, left, right) or 'exit' to quit: ");
        fgets(command, BUFFER_SIZE, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "exit") == 0) {
            running = 0;
            break;
        }

        if (strcmp(command, "takeoff") == 0) {
            printf("Drone taking off...\n");
        } else if (strcmp(command, "land") == 0) {
            printf("Drone landing...\n");
        } else if (strcmp(command, "forward") == 0) {
            printf("Drone moving forward...\n");
        } else if (strcmp(command, "backward") == 0) {
            printf("Drone moving backward...\n");
        } else if (strcmp(command, "left") == 0) {
            printf("Drone moving left...\n");
        } else if (strcmp(command, "right") == 0) {
            printf("Drone moving right...\n");
        } else {
            printf("Unknown command. Please try again.\n");
        }
    }
    return NULL;
}

// Thread function to simulate telemetry data
void *drone_telemetry(void *arg) {
    while (running) {
        printf("Telemetry data: Altitude: 100m, Speed: 10m/s\n");
        usleep(1000000); // wait for 1 second
    }
    return NULL;
}

int main() {
    pthread_t control_thread, telemetry_thread;
    struct termios old_terminal;

    // Signal handling
    signal(SIGINT, signal_handler);
    
    // Set terminal mode to raw
    set_terminal_mode(&old_terminal);

    // Create threads for controlling the drone and telemetry data
    pthread_create(&control_thread, NULL, drone_control, NULL);
    pthread_create(&telemetry_thread, NULL, drone_telemetry, NULL);

    // Wait for threads to finish
    pthread_join(control_thread, NULL);
    pthread_join(telemetry_thread, NULL);

    // Reset terminal settings
    reset_terminal_mode(&old_terminal);

    printf("Exiting the drone control program...\n");
    return 0;
}