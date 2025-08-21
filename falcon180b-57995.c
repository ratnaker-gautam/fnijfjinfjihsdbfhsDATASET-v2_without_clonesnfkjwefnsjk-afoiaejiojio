//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <errno.h>

int main()
{
    int fd;
    struct termios options;
    char filename[20];
    char command[20];
    char response[100];
    int i;

    // Open serial port
    fd = open("/dev/ttyUSB0", O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1)
    {
        perror("Error opening serial port");
        exit(1);
    }

    // Get serial port settings
    if (tcgetattr(fd, &options)!= 0)
    {
        perror("Error getting serial port settings");
        exit(1);
    }

    // Set serial port settings
    options.c_cflag = B9600 | CS8 | CREAD | CLOCAL;
    options.c_iflag = IGNPAR;
    options.c_oflag = 0;
    options.c_lflag = 0;
    options.c_cc[VMIN] = 1;
    options.c_cc[VTIME] = 0;
    if (tcsetattr(fd, TCSANOW, &options)!= 0)
    {
        perror("Error setting serial port settings");
        exit(1);
    }

    // Send command to drone
    strcpy(command, "takeoff\r");
    write(fd, command, strlen(command));

    // Read response from drone
    i = 0;
    while (i < 100)
    {
        if (read(fd, response + i, 1)!= 1)
        {
            perror("Error reading from serial port");
            exit(1);
        }
        if (response[i] == '\n')
        {
            break;
        }
        i++;
    }
    response[i] = '\0';
    printf("Response: %s\n", response);

    // Close serial port
    close(fd);

    return 0;
}