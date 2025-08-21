//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <termios.h>
#include <signal.h>
#include <errno.h>

char *devname = "/dev/ttyACM0";

int main() {
    int fd;
    struct termios newtio, oldtio;
    speed_t baudrate = B9600;

    fd = open(devname, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1) {
        perror("open");
        return 1;
    }

    if (tcgetattr(fd, &oldtio)!= 0) {
        perror("tcgetattr");
        return 2;
    }

    newtio = oldtio;
    newtio.c_cflag = CREAD | CLOCAL;
    newtio.c_iflag = IGNPAR;
    newtio.c_oflag = 0;
    newtio.c_lflag = 0;
    newtio.c_cc[VMIN] = 1;
    newtio.c_cc[VTIME] = 0;

    cfsetispeed(&newtio, baudrate);
    cfsetospeed(&newtio, baudrate);

    if (tcsetattr(fd, TCSANOW, &newtio)!= 0) {
        perror("tcsetattr");
        return 3;
    }

    while (1) {
        char buffer[1024];
        int nbytes;

        nbytes = read(fd, buffer, sizeof(buffer));
        if (nbytes == -1) {
            if (errno!= EAGAIN) {
                perror("read");
                return 4;
            }
        } else if (nbytes == 0) {
            fprintf(stderr, "Connection closed by remote host\n");
            return 5;
        } else {
            buffer[nbytes] = '\0';
            fprintf(stdout, "Received: %s", buffer);
        }
    }

    return 0;
}