//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <signal.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/ioctl.h>

#define BAUDRATE B9600
#define SERIAL_DEVICE "/dev/ttyS0"

int main()
{
    int fd;
    struct termios options;

    // Open the serial port
    fd = open(SERIAL_DEVICE, O_RDWR | O_NOCTTY);
    if (fd == -1)
    {
        perror("Error opening serial port");
        exit(1);
    }

    // Configure the serial port
    tcgetattr(fd, &options);
    options.c_cflag = BAUDRATE | CS8 | CLOCAL | CREAD;
    options.c_iflag = IGNPAR;
    options.c_oflag = 0;
    options.c_lflag = 0;
    tcsetattr(fd, TCSANOW, &options);

    // Send commands to the drone
    char command[100] = "takeoff\r";
    write(fd, command, strlen(command));
    usleep(1000000);

    command[0] = '\0';
    sprintf(command, "move %d %d %d\r", 0, 0, 50);
    write(fd, command, strlen(command));
    usleep(1000000);

    command[0] = '\0';
    sprintf(command, "rotate %d\r", 90);
    write(fd, command, strlen(command));
    usleep(1000000);

    command[0] = '\0';
    sprintf(command, "land\r");
    write(fd, command, strlen(command));
    usleep(1000000);

    // Close the serial port
    close(fd);

    return 0;
}