//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <errno.h>
#include <sys/ioctl.h>

int serial_fd;

void serial_init(char *port) {
    serial_fd = open(port, O_RDWR | O_NOCTTY | O_NDELAY);
    if (serial_fd == -1) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    struct termios options;
    tcgetattr(serial_fd, &options);
    options.c_cflag = B115200 | CS8 | CLOCAL | CREAD;
    options.c_iflag = IGNPAR | IGNBRK;
    options.c_oflag = 0;
    options.c_lflag = 0;
    tcsetattr(serial_fd, TCSANOW, &options);
}

void serial_send(char *data, int len) {
    int n = write(serial_fd, data, len);
    if (n < 0) {
        perror("write");
        exit(EXIT_FAILURE);
    }
}

void serial_receive(char *buffer, int len) {
    int n = read(serial_fd, buffer, len);
    if (n < 0) {
        perror("read");
        exit(EXIT_FAILURE);
    }
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <port>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    char buffer[1024];

    serial_init(argv[1]);

    while (1) {
        // Check for incoming data
        int n = ioctl(serial_fd, FIONREAD, &n);
        if (n < 0) {
            perror("ioctl");
            exit(EXIT_FAILURE);
        }

        if (n > 0) {
            serial_receive(buffer, n);
            printf("Received: %s\n", buffer);
        }

        // Send data
        strcpy(buffer, "Hello from the drone!\n");
        serial_send(buffer, strlen(buffer));
    }

    close(serial_fd);

    return 0;
}