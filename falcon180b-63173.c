//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/time.h>

#define BAUDRATE B9600
#define DEVICE "/dev/ttyUSB0"
#define TIMEOUT 1000

int main() {
    int fd;
    struct termios options;

    fd = open(DEVICE, O_RDWR | O_NOCTTY | O_NDELAY);

    if (fd == -1) {
        perror(DEVICE);
        exit(1);
    }

    memset(&options, 0, sizeof(options));
    options.c_cflag = BAUDRATE | CS8 | CREAD | CLOCAL;
    options.c_iflag = IGNPAR;
    options.c_oflag = 0;
    options.c_lflag = 0;
    options.c_cc[VMIN] = 1;
    options.c_cc[VTIME] = TIMEOUT / 100;

    tcsetattr(fd, TCSANOW, &options);

    char buffer[1024];
    memset(buffer, 0, sizeof(buffer));

    while (1) {
        int bytes_read = read(fd, buffer, sizeof(buffer));

        if (bytes_read == -1) {
            perror("read");
            exit(1);
        }

        if (bytes_read == 0) {
            continue;
        }

        printf("Received Data: %s\n", buffer);

        char response[1024];
        memset(response, 0, sizeof(response));
        sprintf(response, "ACK: %s", buffer);

        write(fd, response, strlen(response));
    }

    close(fd);
    return 0;
}