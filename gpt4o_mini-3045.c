//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <string.h>

#define BAUDRATE B9600
#define SERIAL_PORT "/dev/ttyUSB0"

int setup_serial_port(int fd) {
    struct termios tty;

    if (tcgetattr(fd, &tty) != 0) {
        perror("Error getting term settings");
        return -1;
    }

    cfsetospeed(&tty, BAUDRATE);
    cfsetispeed(&tty, BAUDRATE);
    tty.c_cflag |= (CLOCAL | CREAD);
    tty.c_cflag &= ~PARENB; // No parity
    tty.c_cflag &= ~CSTOPB; // 1 stop bit
    tty.c_cflag &= ~CSIZE;
    tty.c_cflag |= CS8;     // 8 data bits
    tty.c_iflag &= ~(IXON | IXOFF | IXANY); // Disable flow control
    tty.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG); // Raw input
    tty.c_oflag &= ~OPOST;  // Raw output

    tty.c_cc[VMIN] = 1; // Read is non-blocking
    tty.c_cc[VTIME] = 10; // Timeout of 1 second

    tcflush(fd, TCIFLUSH);
    if (tcsetattr(fd, TCSANOW, &tty) != 0) {
        perror("Error setting term attributes");
        return -1;
    }
    return 0;
}

void send_command(int fd, const char *command) {
    write(fd, command, strlen(command));
    write(fd, "\n", 1); // Send newline to terminate command
}

int main() {
    int fd = open(SERIAL_PORT, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1) {
        perror("Error opening port");
        return -1;
    }

    if (setup_serial_port(fd) != 0) {
        close(fd);
        return -1;
    }

    char command[100];
    char exit_command[] = "exit";
    printf("== Drone Remote Control ==\n");
    printf("Commands:\n");
    printf("  'takeoff' - Make the drone take off\n");
    printf("  'land' - Bring the drone back to ground\n");
    printf("  'forward <value>' - Move forward by specified value\n");
    printf("  'backward <value>' - Move backward by specified value\n");
    printf("  'left <value>' - Move left by specified value\n");
    printf("  'right <value>' - Move right by specified value\n");
    printf("  'hover' - Keep the drone in its position\n");
    printf("  'exit' - Exit the remote control\n");

    while (1) {
        printf("> ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Strip newline

        if (strcmp(command, exit_command) == 0) {
            break;
        }

        send_command(fd, command);
        printf("Command sent: %s\n", command);
    }

    close(fd);
    printf("Exiting Drone Remote Control. Goodbye!\n");

    return 0;
}