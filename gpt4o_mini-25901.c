//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <signal.h>
#include <termios.h>
#include <fcntl.h>

#define COMMAND_UP 'w'
#define COMMAND_DOWN 's'
#define COMMAND_LEFT 'a'
#define COMMAND_RIGHT 'd'
#define COMMAND_STOP 'x'

volatile sig_atomic_t stop_program = false;

void handle_sigint(int sig) {
    stop_program = true;
}

void setup_signal_handling() {
    struct sigaction action;
    action.sa_handler = handle_sigint;
    sigemptyset(&action.sa_mask);
    action.sa_flags = 0;

    sigaction(SIGINT, &action, NULL);
}

void configure_terminal() {
    struct termios tty;
    tcgetattr(STDIN_FILENO, &tty);
    tty.c_lflag &= ~(ICANON | ECHO); // disable canonical mode and echo
    tcsetattr(STDIN_FILENO, TCSANOW, &tty);
}

void reset_terminal() {
    struct termios tty;
    tcgetattr(STDIN_FILENO, &tty);
    tty.c_lflag |= (ICANON | ECHO); // re-enable canonical mode and echo
    tcsetattr(STDIN_FILENO, TCSANOW, &tty);
}

char getch() {
    char ch;
    read(STDIN_FILENO, &ch, 1);
    return ch;
}

void send_command_to_drone(char command) {
    // Mock function simulating sending command to a drone
    switch (command) {
        case COMMAND_UP:
            printf("Drone ascending...\n");
            break;
        case COMMAND_DOWN:
            printf("Drone descending...\n");
            break;
        case COMMAND_LEFT:
            printf("Drone moving left...\n");
            break;
        case COMMAND_RIGHT:
            printf("Drone moving right...\n");
            break;
        case COMMAND_STOP:
            printf("Drone stopping all movements...\n");
            break;
        default:
            break;
    }
}

int main() {
    setup_signal_handling();
    configure_terminal();

    printf("Drone Remote Control\n");
    printf("Commands:\n");
    printf("  w - Ascend\n");
    printf("  s - Descend\n");
    printf("  a - Move Left\n");
    printf("  d - Move Right\n");
    printf("  x - Stop\n");
    printf("  Ctrl+C to exit\n");

    while (!stop_program) {
        char command = getch();
        send_command_to_drone(command);
    }

    reset_terminal();
    printf("Exiting Drone Remote Control\n");
    return 0;
}