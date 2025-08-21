//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <termios.h>
#include <string.h>

#define BAUD 9600
#define DEVICE "/dev/ttyACM0"

int main()
{
    int fd;
    speed_t baudrate;
    struct termios options;

    fd = open(DEVICE, O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd == -1)
    {
        printf("Error opening device: %s\n", strerror(errno));
        exit(1);
    }

    baudrate = BAUD;
    if (tcsetattr(fd, TCSANOW, &options)!= 0)
    {
        printf("Error setting attributes: %s\n", strerror(errno));
        exit(1);
    }

    while (1)
    {
        char command[100];
        printf("Enter command: ");
        scanf("%s", command);

        if (strcmp(command, "up") == 0)
        {
            send_command(fd, "UP\r");
        }
        else if (strcmp(command, "down") == 0)
        {
            send_command(fd, "DOWN\r");
        }
        else if (strcmp(command, "left") == 0)
        {
            send_command(fd, "LEFT\r");
        }
        else if (strcmp(command, "right") == 0)
        {
            send_command(fd, "RIGHT\r");
        }
        else if (strcmp(command, "stop") == 0)
        {
            send_command(fd, "STOP\r");
        }
        else if (strcmp(command, "exit") == 0)
        {
            break;
        }
        else
        {
            printf("Invalid command\n");
        }
    }

    close(fd);
    return 0;
}

void send_command(int fd, char *command)
{
    write(fd, command, strlen(command));
    usleep(100000);
}