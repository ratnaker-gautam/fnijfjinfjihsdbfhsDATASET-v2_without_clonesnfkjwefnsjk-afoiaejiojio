//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <string.h>
#include <signal.h>

#define DEVICE "/dev/ttyUSB0" // Replace with your drone's serial device
#define BAUDRATE B115200

// Function to set up the serial communication settings
int setup_serial(int *serial_fd) {
    struct termios options;

    *serial_fd = open(DEVICE, O_RDWR | O_NOCTTY | O_NDELAY);
    if (*serial_fd == -1) {
        perror("Unable to open serial device");
        return -1;
    }

    // Configure serial port
    tcgetattr(*serial_fd, &options);
    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);
    options.c_cflag |= (CLOCAL | CREAD);
    options.c_cflag &= ~PARENB; // No parity
    options.c_cflag &= ~CSTOPB;  // 1 stop bit
    options.c_cflag &= ~CSIZE;
    options.c_cflag |= CS8;       // 8 data bits
    options.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG); // Raw input mode
    options.c_oflag &= ~OPOST;     // Raw output mode

    tcsetattr(*serial_fd, TCSANOW, &options);
    return 0;
}

// Function to send command to the drone
void send_command(int serial_fd, const char *command) {
    int bytes_written = write(serial_fd, command, strlen(command));
    if (bytes_written < 0) {
        perror("Failed to send command");
    }
}

// Function to handle terminal signals
void signal_handler(int signum) {
    printf("\nExiting remote control...\n");
    exit(0);
}

// Main function
int main() {
    int serial_fd;
    char command[50];

    // Register signal handler for clean exit
    signal(SIGINT, signal_handler);

    // Set up serial communication with the drone
    if (setup_serial(&serial_fd) != 0) {
        return 1;
    }

    printf("Drone Remote Control\n");
    printf("Commands:\n");
    printf("  TAKEOFF\n");
    printf("  LAND\n");
    printf("  FORWARD <distance>\n");
    printf("  BACKWARD <distance>\n");
    printf("  LEFT <distance>\n");
    printf("  RIGHT <distance>\n");
    printf("  EXIT\n\n");

    while (1) {
        printf("Enter command: ");
        // Read command from keyboard
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove trailing newline

        if (strcmp(command, "EXIT") == 0) {
            break; // Exit command
        } else {
            // Send command to drone
            send_command(serial_fd, command);
            printf("Command sent: %s\n", command);
        }
    }

    // Close the serial port
    close(serial_fd);
    printf("Serial port closed. Goodbye!\n");
    return 0;
}