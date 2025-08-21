//Falcon-180B DATASET v1.0 Category: Robot movement control ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <string.h>

#define BAUDRATE B9600
#define MODEMDEVICE "/dev/ttyUSB0"
#define MAX_DATA_SIZE 1024

int main() {
    int fd;
    struct termios options;

    fd = open(MODEMDEVICE, O_RDWR | O_NOCTTY);

    if (fd == -1) {
        printf("Error opening %s\n", MODEMDEVICE);
        return 1;
    }

    memset(&options, 0, sizeof(options));
    options.c_cflag = BAUDRATE | CS8 | CREAD | CLOCAL;
    options.c_iflag = IGNPAR;
    options.c_oflag = 0;
    options.c_lflag = 0;
    options.c_cc[VMIN] = 1;
    options.c_cc[VTIME] = 10;

    tcsetattr(fd, TCSANOW, &options);

    char buffer[MAX_DATA_SIZE];
    int bytes_read;

    while (1) {
        bytes_read = read(fd, buffer, MAX_DATA_SIZE);

        if (bytes_read <= 0) {
            printf("Error reading from %s\n", MODEMDEVICE);
            break;
        }

        printf("Received data: %s\n", buffer);
    }

    close(fd);

    return 0;
}