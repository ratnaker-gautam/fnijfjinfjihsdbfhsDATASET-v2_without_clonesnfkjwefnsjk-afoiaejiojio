//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <termios.h>
#include <fcntl.h>

#define MAX_COMMAND_LENGTH 256

// Function to configure terminal settings for character input without echo
void configure_terminal() {
    struct termios new_settings;
    tcgetattr(STDIN_FILENO, &new_settings);
    new_settings.c_lflag &= ~ICANON; // Disable canonical mode
    new_settings.c_lflag &= ~ECHO;    // Disable echo
    tcsetattr(STDIN_FILENO, TCSANOW, &new_settings);
}

// Function to reset terminal settings
void reset_terminal(struct termios *original_settings) {
    tcsetattr(STDIN_FILENO, TCSANOW, original_settings);
}

// Function to read a single character from input
char get_char() {
    char ch;
    read(STDIN_FILENO, &ch, 1);
    return ch;
}

// Function to display the main menu
void display_menu() {
    printf("\n=== C Drone Remote Control ===\n");
    printf("Commands:\n");
    printf("  w: Move Up\n");
    printf("  a: Move Left\n");
    printf("  s: Move Down\n");
    printf("  d: Move Right\n");
    printf("  r: Rotate Clockwise\n");
    printf("  l: Rotate Counterclockwise\n");
    printf("  f: Fly\n");
    printf("  x: Land\n");
    printf("  q: Quit\n");
    printf("===============================\n");
}

// Function to simulate drone command execution
void execute_command(char command) {
    switch (command) {
        case 'w':
            printf("Drone is moving Up.\n");
            break;
        case 'a':
            printf("Drone is moving Left.\n");
            break;
        case 's':
            printf("Drone is moving Down.\n");
            break;
        case 'd':
            printf("Drone is moving Right.\n");
            break;
        case 'r':
            printf("Drone is rotating Clockwise.\n");
            break;
        case 'l':
            printf("Drone is rotating Counterclockwise.\n");
            break;
        case 'f':
            printf("Drone is taking off. Fly mode activated.\n");
            break;
        case 'x':
            printf("Drone is landing.\n");
            break;
        case 'q':
            printf("Exiting program.\n");
            break;
        default:
            printf("Unknown command: %c\n", command);
    }
}

// Main program to control the drone
int main() {
    struct termios original_settings;
    tcgetattr(STDIN_FILENO, &original_settings);

    configure_terminal();

    char command = '\0';

    display_menu();

    // Infinite loop until 'q' is pressed
    while (command != 'q') {
        printf("Enter command: ");
        command = get_char();
        printf("\n"); // Print a new line for better formatting
        execute_command(command);
    }

    reset_terminal(&original_settings);
    return 0;
}