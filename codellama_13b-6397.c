//Code Llama-13B DATASET v1.0 Category: Drone Remote Control ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/ioctl.h>

#define MAX_BUFFER 1024

int main(int argc, char *argv[]) {
    int fd;
    char buffer[MAX_BUFFER];
    int i;

    if (argc < 2) {
        printf("Usage: %s <serial port>\n", argv[0]);
        return 1;
    }

    fd = open(argv[1], O_RDWR | O_NOCTTY);
    if (fd < 0) {
        perror("open");
        return 1;
    }

    struct termios tty;
    if (tcgetattr(fd, &tty) < 0) {
        perror("tcgetattr");
        return 1;
    }

    tty.c_cflag |= (CLOCAL | CREAD);
    tty.c_lflag |= (ICANON | ECHO);
    tty.c_cc[VMIN] = 1;
    tty.c_cc[VTIME] = 5;

    if (tcsetattr(fd, TCSANOW, &tty) < 0) {
        perror("tcsetattr");
        return 1;
    }

    while (1) {
        printf("Enter command: ");
        fgets(buffer, MAX_BUFFER, stdin);

        for (i = 0; i < strlen(buffer); i++) {
            if (buffer[i] == '\n') {
                buffer[i] = '\r';
            }
        }

        if (write(fd, buffer, strlen(buffer)) < 0) {
            perror("write");
            return 1;
        }

        if (read(fd, buffer, MAX_BUFFER) < 0) {
            perror("read");
            return 1;
        }

        printf("Response: %s\n", buffer);
    }

    close(fd);
    return 0;
}