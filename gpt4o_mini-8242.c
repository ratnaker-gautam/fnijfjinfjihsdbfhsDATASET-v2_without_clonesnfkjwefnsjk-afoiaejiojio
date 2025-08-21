//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <termios.h>
#include <fcntl.h>

#define DRONE_PORT "/dev/ttyUSB0" // Replace with your drone's port
#define BUFFER_SIZE 256

// Function to configure terminal for non-canonical mode
void configure_terminal() {
    struct termios newtio;
    tcgetattr(STDIN_FILENO, &newtio);
    newtio.c_lflag &= ~(ICANON | ECHO);
    newtio.c_cc[VMIN] = 1;
    newtio.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &newtio);
}

// Function to reset terminal to original settings
void reset_terminal() {
    struct termios newtio;
    tcgetattr(STDIN_FILENO, &newtio);
    newtio.c_lflag |= (ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newtio);
}

// Function to send command to the drone
void send_command(int serial_fd, const char *command) {
    write(serial_fd, command, strlen(command));
    write(serial_fd, "\n", 1); // End with newline
}

// Function to print drone controls
void print_controls() {
    printf("Drone Remote Control Commands:\n");
    printf("  W - Move Forward\n");
    printf("  S - Move Backward\n");
    printf("  A - Move Left\n");
    printf("  D - Move Right\n");
    printf("  Q - Rotate Left\n");
    printf("  E - Rotate Right\n");
    printf("  X - Land\n");
    printf("  Z - Take Off\n");
    printf("  C - Emergency Stop\n");
    printf("  H - Help\n");
    printf("  Esc - Exit\n");
}

// Main function
int main() {
    int serial_fd = open(DRONE_PORT, O_RDWR | O_NOCTTY | O_NDELAY);
    if (serial_fd == -1) {
        perror("Error opening drone device");
        return EXIT_FAILURE;
    }

    configure_terminal();
    char input;
    print_controls();

    while (1) {
        input = getchar();
        
        if (input == 27) { // ESC key
            printf("Exiting...\n");
            break;
        }
        
        switch (input) {
            case 'W':
            case 'w':
                send_command(serial_fd, "FORWARD");
                break;
            case 'S':
            case 's':
                send_command(serial_fd, "BACKWARD");
                break;
            case 'A':
            case 'a':
                send_command(serial_fd, "LEFT");
                break;
            case 'D':
            case 'd':
                send_command(serial_fd, "RIGHT");
                break;
            case 'Q':
            case 'q':
                send_command(serial_fd, "ROTATE_LEFT");
                break;
            case 'E':
            case 'e':
                send_command(serial_fd, "ROTATE_RIGHT");
                break;
            case 'X':
            case 'x':
                send_command(serial_fd, "LAND");
                break;
            case 'Z':
            case 'z':
                send_command(serial_fd, "TAKEOFF");
                break;
            case 'C':
            case 'c':
                send_command(serial_fd, "EMERGENCY_STOP");
                break;
            case 'H':
            case 'h':
                print_controls();
                break;
            default:
                printf("Invalid command!\n");
                break;
        }
    }

    reset_terminal();
    close(serial_fd);
    return EXIT_SUCCESS;
}