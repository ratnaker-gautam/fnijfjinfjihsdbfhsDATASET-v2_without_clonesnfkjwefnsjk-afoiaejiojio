//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <termios.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/time.h>
#include <pthread.h>

#define BAUDRATE B9600
#define DEVICE "/dev/ttyUSB0"

int fd;
struct termios oldtio, newtio;
pthread_t thread_id;

void *transmit(void *arg) {
    char buffer[1024];
    int bytes_read;
    while (1) {
        bytes_read = read(fd, buffer, sizeof(buffer));
        if (bytes_read <= 0) {
            break;
        }
        write(1, buffer, bytes_read);
    }
    return NULL;
}

int main() {
    fd = open(DEVICE, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    if (tcgetattr(fd, &oldtio)!= 0) {
        perror("tcgetattr");
        exit(1);
    }

    newtio = oldtio;
    cfsetispeed(&newtio, BAUDRATE);
    cfsetospeed(&newtio, BAUDRATE);

    if (tcsetattr(fd, TCSANOW, &newtio)!= 0) {
        perror("tcsetattr");
        exit(1);
    }

    pthread_create(&thread_id, NULL, transmit, NULL);

    while (1) {
        char c;
        read(0, &c, 1);
        write(fd, &c, 1);
    }

    close(fd);
    return 0;
}