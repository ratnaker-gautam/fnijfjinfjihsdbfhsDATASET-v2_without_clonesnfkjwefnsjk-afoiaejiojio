//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>

#define SERIAL_PORT "/dev/ttyUSB0" // The serial port where the drone is connected

void init_serial(int *serial_fd) {
    *serial_fd = open(SERIAL_PORT, O_RDWR | O_NOCTTY | O_NDELAY);
    if (*serial_fd == -1) {
        perror("Failed to open serial port");
        exit(EXIT_FAILURE);
    }

    struct termios options;
    tcgetattr(*serial_fd, &options);
    cfsetispeed(&options, B9600);
    cfsetospeed(&options, B9600);
    options.c_cflag |= (CLOCAL | CREAD);
    options.c_cflag &= ~PARENB; // No parity
    options.c_cflag &= ~CSTOPB; // 1 stop bit
    options.c_cflag &= ~CSIZE; // Mask the character size bits
    options.c_cflag |= CS8; // 8 data bits
    tcsetattr(*serial_fd, TCSANOW, &options);
}

void send_command(int serial_fd, const char *command) {
    int n = write(serial_fd, command, strlen(command));
    if (n < 0) {
        perror("Write failed");
        exit(EXIT_FAILURE);
    }
}

void drone_controller() {
    printf("🚁 Welcome to the Drone Remote Control! 🚁\n");
    
    int serial_fd;
    init_serial(&serial_fd);

    char command[100];
    while (1) {
        printf("Enter command (takeoff, land, left, right, forward, backward or exit): ");
        if (fgets(command, sizeof(command), stdin) == NULL) {
            perror("Error reading command");
            continue;
        }
        // Remove newline character
        command[strcspn(command, "\n")] = 0;

        if (strcmp(command, "exit") == 0) {
            printf("🚁 Exiting Drone Control! 🚁\n");
            break;
        } else if (strcmp(command, "takeoff") == 0) {
            send_command(serial_fd, "TAKEOFF\n");
            printf("🚀 Drone is taking off!\n");
        } else if (strcmp(command, "land") == 0) {
            send_command(serial_fd, "LAND\n");
            printf("🌏 Drone is landing!\n");
        } else if (strcmp(command, "left") == 0) {
            send_command(serial_fd, "LEFT\n");
            printf("⬅️ Drone is moving left!\n");
        } else if (strcmp(command, "right") == 0) {
            send_command(serial_fd, "RIGHT\n");
            printf("➡️ Drone is moving right!\n");
        } else if (strcmp(command, "forward") == 0) {
            send_command(serial_fd, "FORWARD\n");
            printf("⬆️ Drone is moving forward!\n");
        } else if (strcmp(command, "backward") == 0) {
            send_command(serial_fd, "BACKWARD\n");
            printf("⬇️ Drone is moving backward!\n");
        } else {
            printf("⚠️ Unknown command! Please try again.\n");
        }
    }

    close(serial_fd);
}

int main() {
    drone_controller();
    return 0;
}