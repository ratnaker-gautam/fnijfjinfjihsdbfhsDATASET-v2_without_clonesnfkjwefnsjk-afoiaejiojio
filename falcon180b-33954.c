//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/ioctl.h>
#include <time.h>

#define BAUDRATE B9600
#define DEVICE "/dev/ttyUSB0"
#define MAX_DATA_SIZE 1024

int main(void)
{
    int fd;
    struct termios options;
    char buffer[MAX_DATA_SIZE];
    int bytes_read;

    fd = open(DEVICE, O_RDWR);

    if (fd == -1)
    {
        perror("Error opening port");
        exit(1);
    }

    memset(&options, 0, sizeof(options));

    options.c_cflag = BAUDRATE | CS8 | CREAD | CLOCAL;
    options.c_iflag = IGNPAR;
    options.c_oflag = 0;
    options.c_lflag = 0;
    options.c_cc[VMIN] = 1;
    options.c_cc[VTIME] = 0;

    if (tcsetattr(fd, TCSANOW, &options)!= 0)
    {
        perror("Error setting port options");
        exit(1);
    }

    while (1)
    {
        bytes_read = read(fd, buffer, MAX_DATA_SIZE);

        if (bytes_read > 0)
        {
            buffer[bytes_read] = '\0';
            printf("Received: %s\n", buffer);
        }

        memset(buffer, 0, MAX_DATA_SIZE);

        time_t now = time(NULL);
        struct tm *time_info = localtime(&now);

        char datetime[80];
        strftime(datetime, 80, "%Y-%m-%d %H:%M:%S", time_info);

        snprintf(buffer, MAX_DATA_SIZE, "Drone: %s\n", datetime);

        if (write(fd, buffer, strlen(buffer))!= strlen(buffer))
        {
            perror("Error writing to port");
            exit(1);
        }

        usleep(100000);
    }

    close(fd);

    return 0;
}