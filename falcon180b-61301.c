//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <termios.h>

#define BAUDRATE B9600
#define PORT "/dev/ttyUSB0"
#define LIGHT_ON "1"
#define LIGHT_OFF "0"

int main() {
    int fd;
    struct termios options;

    // Open serial port
    fd = open(PORT, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    // Set serial port options
    memset(&options, 0, sizeof(options));
    options.c_cflag = BAUDRATE | CS8 | CREAD | CLOCAL;
    options.c_iflag = IGNPAR;
    options.c_oflag = 0;
    options.c_lflag = 0;
    options.c_cc[VTIME] = 5;
    options.c_cc[VMIN] = 0;

    if (tcsetattr(fd, TCSANOW, &options)!= 0) {
        perror("tcsetattr");
        exit(1);
    }

    // Turn on light
    write(fd, LIGHT_ON, strlen(LIGHT_ON));
    sleep(1);

    // Turn off light
    write(fd, LIGHT_OFF, strlen(LIGHT_OFF));
    sleep(1);

    // Close serial port
    close(fd);

    return 0;
}