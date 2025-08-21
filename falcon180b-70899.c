//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <pthread.h>

#define BAUDRATE B115200
#define SERIAL_PORT "/dev/ttyS0"

struct termios oldtio, newtio;

void set_interface_attribs(int fd, int speed, int parity)
{
    tcflush(fd, TCIFLUSH);
    tcsetattr(fd, TCSANOW, &newtio);
}

void reset_interface_attribs(int fd)
{
    tcsetattr(fd, TCSANOW, &oldtio);
}

void *read_thread(void *arg)
{
    int fd = (int)arg;
    char buffer[1024];

    while(1) {
        memset(buffer, 0, sizeof(buffer));
        read(fd, buffer, sizeof(buffer));
        printf("Received: %s\n", buffer);
    }

    return NULL;
}

int main()
{
    int fd;
    pthread_t thread_id;

    fd = open(SERIAL_PORT, O_RDWR | O_NOCTTY | O_NDELAY);

    if(fd == -1) {
        printf("Failed to open %s\n", SERIAL_PORT);
        exit(1);
    }

    memset(&oldtio, 0, sizeof(oldtio));
    memset(&newtio, 0, sizeof(newtio));

    if(tcgetattr(fd, &oldtio)!= 0) {
        printf("tcgetattr error\n");
        exit(1);
    }

    newtio = oldtio;
    newtio.c_cflag = BAUDRATE | CS8 | CLOCAL | CREAD;
    newtio.c_iflag = IGNPAR;

    if(tcsetattr(fd, TCSANOW, &newtio)!= 0) {
        printf("tcsetattr error\n");
        exit(1);
    }

    pthread_create(&thread_id, NULL, read_thread, (void *)fd);

    while(1) {
        sleep(1);
    }

    return 0;
}