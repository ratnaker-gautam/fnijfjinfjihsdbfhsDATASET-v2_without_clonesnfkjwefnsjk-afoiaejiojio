//Falcon2-11B DATASET v1.0 Category: Temperature monitor ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <termios.h>

#define TEMPERATURE_FILE "/sys/class/thermal/thermal_zone0/temp"
#define DEVICE_FILE "/dev/ttyUSB0"
#define BAUDRATE 9600
#define BUFFER_SIZE 1024

int main() {
    int fd;
    struct termios old_termios, new_termios;
    char buffer[BUFFER_SIZE];

    // Get current terminal settings
    tcgetattr(STDIN_FILENO, &old_termios);

    // Set new terminal settings
    new_termios = old_termios;
    new_termios.c_cflag &= ~PARENB; // Clear parity bit
    new_termios.c_cflag |= CS8; // Set data bits to 8
    new_termios.c_iflag &= ~(IXON | IXOFF | IXANY); // Disable software flow control
    new_termios.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG); // Disable canonical mode, echo, echo erase, and ICANON
    new_termios.c_oflag &= ~OPOST; // Disable output processing
    new_termios.c_cc[VTIME] = 0; // Set read timeout to 0
    new_termios.c_cc[VMIN] = 0; // Set write timeout to 0

    // Apply new settings
    tcsetattr(STDIN_FILENO, TCSANOW, &new_termios);

    // Open temperature file
    fd = open(TEMPERATURE_FILE, O_RDONLY);
    if (fd == -1) {
        perror("Failed to open temperature file");
        return 1;
    }

    // Read temperature
    read(fd, buffer, BUFFER_SIZE);

    // Close file
    close(fd);

    // Restore original terminal settings
    tcsetattr(STDIN_FILENO, TCSANOW, &old_termios);

    printf("Temperature: %s\n", buffer);

    return 0;
}