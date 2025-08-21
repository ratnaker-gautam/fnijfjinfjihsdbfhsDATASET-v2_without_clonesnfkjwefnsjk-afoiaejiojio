//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <signal.h>

#define BUFFER_SIZE 1024

int drone_mode = 0; // 0: Idle, 1: Flying
int running = 1;

void sigint_handler(int sig) {
    running = 0; // Stop the program gracefully
}

void setup_signal_handling() {
    struct sigaction sa;
    sa.sa_handler = sigint_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, NULL);
}

int getch(void) {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO); // Disable canonical mode and echo
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

void print_options() {
    printf("-------- Drone Control --------\n");
    printf("Commands:\n");
    printf("    'w' - Ascend\n");
    printf("    's' - Descend\n");
    printf("    'a' - Turn Left\n");
    printf("    'd' - Turn Right\n");
    printf("    'f' - Move Forward\n");
    printf("    'b' - Move Backward\n");
    printf("    'x' - Land\n");
    printf("    'q' - Quit\n");
    printf("------------------------------\n");
}

void handle_commands(char command) {
    switch (command) {
        case 'w':
            if (drone_mode == 1)
                printf("Drone ascending...\n");
            else
                printf("Drone is not flying. Please take off first!\n");
            break;
        case 's':
            if (drone_mode == 1)
                printf("Drone descending...\n");
            else
                printf("Drone is not flying. Please take off first!\n");
            break;
        case 'a':
            if (drone_mode == 1)
                printf("Drone turning left...\n");
            else
                printf("Drone is not flying. Please take off first!\n");
            break;
        case 'd':
            if (drone_mode == 1)
                printf("Drone turning right...\n");
            else
                printf("Drone is not flying. Please take off first!\n");
            break;
        case 'f':
            if (drone_mode == 1)
                printf("Drone moving forward...\n");
            else
                printf("Drone is not flying. Please take off first!\n");
            break;
        case 'b':
            if (drone_mode == 1)
                printf("Drone moving backward...\n");
            else
                printf("Drone is not flying. Please take off first!\n");
            break;
        case 'x':
            if (drone_mode == 1) {
                drone_mode = 0;
                printf("Drone landing...\n");
            } else {
                printf("Drone is already landed.\n");
            }
            break;
        case 't':
            if (drone_mode == 0) {
                drone_mode = 1;
                printf("Drone taking off...\n");
            } else {
                printf("Drone is already flying.\n");
            }
            break;
        case 'q':
            running = 0; // Exit the loop
            break;
        default:
            printf("Unknown command: '%c'. Please try again.\n", command);
            break;
    }
}

int main() {
    setup_signal_handling();
    char command;

    print_options();

    while (running) {
        command = getch(); // Listen for commands
        handle_commands(command);
    }

    printf("Shutting down drone control program.\n");
    return 0;
}