//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define BAUDRATE B9600
#define SERIAL_PORT "/dev/ttyS0"
#define BUFFER_SIZE 1024

int serial_fd;
char read_buffer[BUFFER_SIZE];
pthread_t read_thread;

void *serial_read(void *arg)
{
    int bytes_read;

    while (1)
    {
        bytes_read = read(serial_fd, read_buffer, BUFFER_SIZE);

        if (bytes_read <= 0)
        {
            if (errno!= EAGAIN)
                perror("serial read error");
        }
        else
        {
            read_buffer[bytes_read] = '\0';
            printf("%s", read_buffer);
        }
    }

    return NULL;
}

int main()
{
    struct termios options;
    int err;

    serial_fd = open(SERIAL_PORT, O_RDWR | O_NOCTTY | O_NDELAY);

    if (serial_fd == -1)
    {
        perror("serial open error");
        return 1;
    }

    memset(&options, 0, sizeof(options));

    options.c_cflag = BAUDRATE | CS8 | CLOCAL | CREAD;
    options.c_iflag = IGNBRK;
    options.c_oflag = 0;
    options.c_lflag = 0;
    options.c_cc[VMIN] = 1;
    options.c_cc[VTIME] = 0;

    err = tcsetattr(serial_fd, TCSANOW, &options);

    if (err!= 0)
    {
        perror("tcsetattr error");
        return 1;
    }

    pthread_create(&read_thread, NULL, serial_read, NULL);

    while (1)
    {
        sleep(1);
    }

    return 0;
}