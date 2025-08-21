//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <signal.h>

#define BUFFER_SIZE 256

volatile sig_atomic_t stop_signal = 0;

void handle_signal(int signal) {
    stop_signal = 1;
}

void setup_terminal() {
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

void drone_move(const char *direction) {
    printf("Drone is moving %s...\n", direction);
    fflush(stdout);
}

void drone_land() {
    printf("Initiating landing sequence...\n");
    fflush(stdout);
}

void drone_takeoff() {
    printf("Ascending to the skies!\n");
    fflush(stdout);
}

void handle_command(char command) {
    switch (command) {
        case 'w':
            drone_move("up");
            break;
        case 's':
            drone_move("down");
            break;
        case 'a':
            drone_move("left");
            break;
        case 'd':
            drone_move("right");
            break;
        case 't':
            drone_takeoff();
            break;
        case 'l':
            drone_land();
            break;
        case 'q':
            printf("Quitting the program...\n");
            fflush(stdout);
            reset_terminal();
            exit(0);
            break;
        default:
            printf("Unknown command: '%c'\n", command);
            break;
    }
}

void display_instructions() {
    printf("Drone Remote Control\n");
    printf("Commands:\n");
    printf("  w - Move up\n");
    printf("  s - Move down\n");
    printf("  a - Move left\n");
    printf("  d - Move right\n");
    printf("  t - Take off\n");
    printf("  l - Land\n");
    printf("  q - Quit\n");
}

int main() {
    setup_terminal();
    signal(SIGINT, handle_signal);

    display_instructions();

    char input;
    
    while (!stop_signal) {
        if (read(STDIN_FILENO, &input, 1) > 0) {
            handle_command(input);
        }

        // Adding a small delay to reduce CPU usage
        usleep(10000);
    }

    reset_terminal();
    return 0;
}