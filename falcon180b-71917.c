//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/ioctl.h>

#define BAUDRATE B9600
#define DEVICE "/dev/ttyUSB0"

int main() {
    int fd;
    struct termios options;

    fd = open(DEVICE, O_RDWR);
    if (fd < 0) {
        printf("Error opening %s\n", DEVICE);
        exit(1);
    }

    memset(&options, 0, sizeof(options));
    options.c_cflag = BAUDRATE | CS8 | CLOCAL | CREAD;
    options.c_iflag = IGNPAR;
    options.c_oflag = 0;
    options.c_lflag = 0;

    if (tcsetattr(fd, TCSANOW, &options) < 0) {
        printf("Error setting attributes for %s\n", DEVICE);
        exit(1);
    }

    while (1) {
        char input[100];
        printf("Enter command: ");
        fgets(input, 100, stdin);

        if (strcmp(input, "on") == 0) {
            write(fd, "1", 1);
        } else if (strcmp(input, "off") == 0) {
            write(fd, "0", 1);
        } else if (strcmp(input, "dim") == 0) {
            write(fd, "d", 1);
        } else {
            printf("Invalid command\n");
        }
    }

    close(fd);
    return 0;
}