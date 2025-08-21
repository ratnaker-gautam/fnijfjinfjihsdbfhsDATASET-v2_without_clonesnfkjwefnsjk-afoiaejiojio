//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <pthread.h>

#define BAUDRATE B9600
#define SERIAL_PORT "/dev/ttyACM0"

unsigned char buffer[100];
int buffer_index = 0;

void *serial_read(void *arg)
{
    int fd = *(int *) arg;
    int nbytes;

    while(1)
    {
        nbytes = read(fd, &buffer[buffer_index], 1);
        if(nbytes <= 0)
        {
            break;
        }
        else
        {
            buffer_index++;
            if(buffer_index == sizeof(buffer))
            {
                buffer_index = 0;
            }
        }
    }

    return NULL;
}

int main()
{
    int fd;
    int nbytes;
    struct termios options;
    pthread_t thread_id;

    fd = open(SERIAL_PORT, O_RDWR | O_NOCTTY | O_NDELAY);

    if(fd == -1)
    {
        perror("Error opening serial port");
        exit(1);
    }

    memset(&options, 0, sizeof(options));
    options.c_cflag = BAUDRATE | CS8 | CLOCAL | CREAD;
    options.c_iflag = IGNPAR;
    options.c_oflag = 0;
    options.c_lflag = 0;
    options.c_cc[VMIN] = 1;
    options.c_cc[VTIME] = 10;

    if(tcsetattr(fd, TCSANOW, &options)!= 0)
    {
        perror("Error setting serial port options");
        exit(1);
    }

    pthread_create(&thread_id, NULL, serial_read, (void *) &fd);

    while(1)
    {
        nbytes = write(fd, "AT\r", 3);
        if(nbytes <= 0)
        {
            perror("Error writing to serial port");
            exit(1);
        }
        usleep(100000);
    }

    return 0;
}