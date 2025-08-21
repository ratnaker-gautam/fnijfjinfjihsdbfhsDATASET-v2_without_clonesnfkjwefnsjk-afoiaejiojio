//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <termios.h>
#include <fcntl.h>

#define COMMAND_BUFFER_SIZE 100

void set_terminal_mode() {
    struct termios newt;
    tcgetattr(STDIN_FILENO, &newt);          // Get current terminal settings
    newt.c_lflag &= ~(ICANON | ECHO);        // Disable canonical mode and echo
    tcsetattr(STDIN_FILENO, TCSANOW, &newt); // Set new settings
}

void reset_terminal_mode() {
    struct termios oldt;
    tcgetattr(STDIN_FILENO, &oldt);
    oldt.c_lflag |= (ICANON | ECHO);         // Re-enable canonical mode and echo
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt); // Reset to old settings
}

char get_char() {
    char buf = 0;
    if (read(STDIN_FILENO, &buf, 1) < 0) {
        perror("read");
        exit(EXIT_FAILURE);
    }
    return (buf);
}

void display_controls() {
    printf("\nDrone Remote Controller\n");
    printf("------------------------\n");
    printf("Use the following commands to control the drone:\n");
    printf("   W: Move Up\n");
    printf("   S: Move Down\n");
    printf("   A: Move Left\n");
    printf("   D: Move Right\n");
    printf("   R: Rotate Clockwise\n");
    printf("   T: Rotate Counter-Clockwise\n");
    printf("   Q: Quit\n");
    printf("------------------------\n");
}

void process_command(char command) {
    switch (command) {
        case 'w':
            printf("Drone is moving UP.\n");
            break;
        case 's':
            printf("Drone is moving DOWN.\n");
            break;
        case 'a':
            printf("Drone is moving LEFT.\n");
            break;
        case 'd':
            printf("Drone is moving RIGHT.\n");
            break;
        case 'r':
            printf("Drone is rotating CLOCKWISE.\n");
            break;
        case 't':
            printf("Drone is rotating COUNTER-CLOCKWISE.\n");
            break;
        case 'q':
            printf("Quitting the control interface.\n");
            exit(0);
        default:
            printf("Invalid command! Please use W, A, S, D, R, T, or Q.\n");
            break;
    }
}

int main() {
    char command;

    set_terminal_mode(); // Set terminal to raw mode
    display_controls();   // Show control instructions

    while (1) {
        printf("Enter command: ");
        command = get_char(); // Get single character input
        process_command(command); // Process command

        // Shape-shifting simulation
        if (command == 'w') {
            printf("Drone is taking flight...\n");
            sleep(1);
            printf("Shape-shifting into a bird...\n");
            sleep(1);
        } else if (command == 's') {
            printf("Drone is landing...\n");
            sleep(1);
            printf("Shape-shifting into an airplane...\n");
            sleep(1);
        } else if (command == 'a' || command == 'd') {
            printf("Drone is changing direction...\n");
            sleep(1);
            printf("Shape-shifting into a helicopter...\n");
            sleep(1);
        }

        printf("\n");
    }

    reset_terminal_mode(); // Reset terminal settings before exit
    return 0;
}