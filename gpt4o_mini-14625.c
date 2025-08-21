//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <termios.h>
#include <errno.h>

#define PORT "/dev/ttyUSB0"
#define BUFFER_SIZE 256

// Function to configure serial port settings
void configureSerialPort(int fd) {
    struct termios options;
    tcgetattr(fd, &options);
    cfsetispeed(&options, B9600);
    cfsetospeed(&options, B9600);
    options.c_cflag |= (CLOCAL | CREAD);
    options.c_cflag &= ~PARENB; // No parity
    options.c_cflag &= ~CSTOPB; // 1 stop bit
    options.c_cflag &= ~CSIZE;
    options.c_cflag |= CS8;      // 8 data bits
    options.c_iflag &= ~(IXON | IXOFF | IXANY); // No flow control
    options.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG); // Raw mode
    tcsetattr(fd, TCSANOW, &options);
}

// Function to send drone command
void sendCommand(int fd, const char *command) {
    write(fd, command, strlen(command));
}

// Function to display help for using the remote control
void displayHelp() {
    printf("Drone Remote Control Commands:\n");
    printf("  'w'  - Move Forward\n");
    printf("  's'  - Move Backward\n");
    printf("  'a'  - Turn Left\n");
    printf("  'd'  - Turn Right\n");
    printf("  'x'  - Land\n");
    printf("  'r'  - Take Off\n");
    printf("  'q'  - Quit\n");
    printf("  'h'  - Show Help\n");
}

// Main function
int main() {
    int fd = open(PORT, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1) {
        perror("Unable to open serial port");
        return EXIT_FAILURE;
    }

    configureSerialPort(fd);
    char command[BUFFER_SIZE];
    char input;
    
    displayHelp();

    while (1) {
        printf("Enter Command: ");
        input = getchar();
        getchar(); // Consume newline

        switch (input) {
            case 'w':
                strcpy(command, "MOVE FORWARD\n");
                break;
            case 's':
                strcpy(command, "MOVE BACKWARD\n");
                break;
            case 'a':
                strcpy(command, "TURN LEFT\n");
                break;
            case 'd':
                strcpy(command, "TURN RIGHT\n");
                break;
            case 'x':
                strcpy(command, "LAND\n");
                break;
            case 'r':
                strcpy(command, "TAKE OFF\n");
                break;
            case 'q':
                printf("Exiting program.\n");
                close(fd);
                return EXIT_SUCCESS;
            case 'h':
                displayHelp();
                continue; // Skip sending command
            default:
                printf("Invalid Command! Type 'h' for help.\n");
                continue; // Skip sending command
        }

        sendCommand(fd, command);
        printf("Command Sent: %s", command);
    }

    close(fd);
    return EXIT_SUCCESS;
}