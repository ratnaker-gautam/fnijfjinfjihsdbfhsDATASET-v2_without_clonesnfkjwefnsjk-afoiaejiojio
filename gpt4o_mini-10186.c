//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <termios.h>

#define MAX_COMMAND_LENGTH 100
#define DRONE_COMMAND_PORT "/dev/ttyUSB0" // Example port for drone commands

int configure_serial_port(int fd) {
    struct termios options;

    // Get the current options for the port
    tcgetattr(fd, &options);

    // Set the baud rates
    cfsetispeed(&options, B115200);
    cfsetospeed(&options, B115200);

    // Set 8 data bits
    options.c_cflag &= ~CSIZE;
    options.c_cflag |= CS8;

    // Enable receiver and set local mode
    options.c_cflag |= (CLOCAL | CREAD);

    // Set non-canonical mode - no echo
    options.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);
    
    // Set up the new options immediately
    tcsetattr(fd, TCSANOW, &options);
    
    return 0;
}

void send_command(int fd, const char *command) {
    write(fd, command, strlen(command));
}

void print_instructions() {
    printf("Drone Remote Control Commands:\n");
    printf("  F - Forward\n");
    printf("  B - Backward\n");
    printf("  L - Left\n");
    printf("  R - Right\n");
    printf("  U - Up\n");
    printf("  D - Down\n");
    printf("  H - Hover\n");
    printf("  Q - Quit\n");
    printf("Enter your command: ");
}

int main() {
    int fd;
    char command[MAX_COMMAND_LENGTH];

    // Open the drone command port
    fd = open(DRONE_COMMAND_PORT, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1) {
        perror("Unable to open drone command port");
        return -1;
    }

    // Configure the serial port
    if (configure_serial_port(fd) < 0) {
        perror("Failed to configure serial port");
        close(fd);
        return -1;
    }

    while (1) {
        print_instructions();
        fgets(command, MAX_COMMAND_LENGTH, stdin); // Read user input

        // Remove trailing newline character if present
        command[strcspn(command, "\n")] = 0;

        // Handle commands
        if (strcmp(command, "Q") == 0) {
            printf("Quitting the drone remote control.\n");
            break;
        } else if (strcmp(command, "F") == 0) {
            send_command(fd, "MOVE FORWARD\n");
        } else if (strcmp(command, "B") == 0) {
            send_command(fd, "MOVE BACKWARD\n");
        } else if (strcmp(command, "L") == 0) {
            send_command(fd, "TURN LEFT\n");
        } else if (strcmp(command, "R") == 0) {
            send_command(fd, "TURN RIGHT\n");
        } else if (strcmp(command, "U") == 0) {
            send_command(fd, "ASCEND\n");
        } else if (strcmp(command, "D") == 0) {
            send_command(fd, "DESCEND\n");
        } else if (strcmp(command, "H") == 0) {
            send_command(fd, "HOVER\n");
        } else {
            printf("Invalid command. Please try again.\n");
        }
    }

    // Close the serial port
    close(fd);
    return 0;
}