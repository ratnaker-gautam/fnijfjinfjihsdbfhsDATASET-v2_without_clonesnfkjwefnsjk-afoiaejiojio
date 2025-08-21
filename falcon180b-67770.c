//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/ioctl.h>

#define BAUDRATE B115200
#define SERIAL_PORT "/dev/ttyUSB0"

int main() {
    int fd;
    struct termios options;

    fd = open(SERIAL_PORT, O_RDWR | O_NOCTTY | O_NDELAY);

    if (fd == -1) {
        printf("Error: Failed to open serial port %s\n", SERIAL_PORT);
        exit(1);
    }

    tcgetattr(fd, &options);

    cfsetispeed(&options, BAUDRATE);
    cfsetospeed(&options, BAUDRATE);

    options.c_cflag |= (CLOCAL | CREAD);
    options.c_cflag &= ~(CSIZE | PARENB);
    options.c_cflag |= CS8;
    options.c_oflag = 0;
    options.c_lflag = 0;

    tcsetattr(fd, TCSANOW, &options);

    while (1) {
        char input[1024];
        int bytes_read = read(fd, input, sizeof(input));

        if (bytes_read <= 0) {
            printf("Error: Failed to read from serial port\n");
            break;
        }

        input[bytes_read] = '\0';
        printf("Received data: %s", input);

        char output[1024] = "ACK";
        write(fd, output, strlen(output));
    }

    close(fd);
    return 0;
}