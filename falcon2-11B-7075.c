//Falcon2-11B DATASET v1.0 Category: Temperature monitor ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <signal.h>
#include <termios.h>

void temperature_monitor(void) {
    int fd, ret;
    struct termios options;

    // Open /dev/ttyS0 (serial port)
    fd = open("/dev/ttyS0", O_RDWR | O_NOCTTY | O_NONBLOCK);
    if (fd == -1) {
        perror("Failed to open serial port");
        exit(EXIT_FAILURE);
    }

    // Get current terminal options
    ret = tcgetattr(fd, &options);
    if (ret == -1) {
        perror("Failed to get terminal attributes");
        exit(EXIT_FAILURE);
    }

    // Set new terminal options
    options.c_cflag &= ~PARENB;  // disable parity
    options.c_cflag |= CLOCAL;  // ignore modem control lines
    options.c_cflag &= ~CSTOPB;  // disable hardware flow control
    options.c_cflag &= ~CRTSCTS;  // disable software flow control
    options.c_cflag |= CREAD | CS8;  // enable reading and 8-bit characters
    options.c_iflag &= ~(IXON | IXOFF | IXANY);  // disable software flow control
    options.c_iflag &= ~(ICRNL | INLCR | IGNCR | ICRNL);  // disable line-feed processing
    options.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);  // disable canonical mode, echoing, and signal processing
    options.c_oflag &= ~OPOST;  // disable output processing
    options.c_iflag &= ~(IXON | IXOFF | IXANY);  // disable software flow control
    options.c_oflag &= ~OPOST;  // disable output processing
    options.c_cc[VMIN] = 0;  // read min number of bytes
    options.c_cc[VTIME] = 0;  // read min time in ms

    // Apply new terminal options
    ret = tcsetattr(fd, TCSANOW, &options);
    if (ret == -1) {
        perror("Failed to set terminal attributes");
        exit(EXIT_FAILURE);
    }

    // Read temperature data from serial port
    char buffer[128];
    while (1) {
        ret = read(fd, buffer, sizeof(buffer));
        if (ret == -1) {
            perror("Failed to read temperature data");
            exit(EXIT_FAILURE);
        }
        printf("Temperature: %s\n", buffer);

        // Wait for 1 second before reading next temperature data
        usleep(1000000);
    }

    close(fd);
}

int main(void) {
    signal(SIGINT, SIG_DFL);  // ignore SIGINT (Ctrl+C)
    signal(SIGTERM, SIG_DFL);  // ignore SIGTERM (Ctrl+D)

    temperature_monitor();

    return 0;
}