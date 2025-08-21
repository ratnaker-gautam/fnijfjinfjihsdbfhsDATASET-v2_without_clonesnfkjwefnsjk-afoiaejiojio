//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>

#define BAUDRATE B9600

int main(int argc, char **argv)
{
    int fd;
    char *port = "/dev/ttyUSB0";
    char buf[1024];
    struct termios tio;

    if (argc > 1)
        port = argv[1];

    fd = open(port, O_RDWR | O_NOCTTY);
    if (fd < 0) {
        perror("open");
        return -1;
    }

    memset(&tio, 0, sizeof(tio));
    tio.c_cflag = BAUDRATE | CS8 | CLOCAL | CREAD;
    tio.c_iflag = IGNPAR;
    tio.c_oflag = 0;
    tio.c_lflag = 0;
    tio.c_cc[VTIME] = 0;
    tio.c_cc[VMIN] = 1;

    if (tcsetattr(fd, TCSANOW, &tio) < 0) {
        perror("tcsetattr");
        close(fd);
        return -1;
    }

    while (1) {
        int n;

        n = read(fd, buf, sizeof(buf));
        if (n < 0) {
            perror("read");
            close(fd);
            return -1;
        }

        if (n > 0) {
            buf[n] = '\0';
            printf("Received: %s", buf);
        }

        n = write(fd, "Hello from the other side\n", 26);
        if (n < 0) {
            perror("write");
            close(fd);
            return -1;
        }
    }

    close(fd);

    return 0;
}