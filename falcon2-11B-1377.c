//Falcon2-11B DATASET v1.0 Category: Drone Remote Control ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <string.h>
#include <sys/ioctl.h>
#include <errno.h>

int main(int argc, char *argv[])
{
    int fd, ret;
    struct termios oldtio, newtio;
    char input_char;
    char command[128];

    if (argc!= 2)
    {
        fprintf(stderr, "Usage: %s <serial port>\n", argv[0]);
        exit(1);
    }

    fd = open(argv[1], O_RDWR | O_NOCTTY | O_NDELAY);
    if (fd < 0)
    {
        perror("open");
        exit(1);
    }

    if (tcgetattr(fd, &oldtio) < 0)
    {
        perror("tcgetattr");
        exit(1);
    }

    bzero(&newtio, sizeof(newtio));
    newtio = oldtio;
    newtio.c_cflag |= (CLOCAL | CREAD);
    newtio.c_cc[VMIN] = 0;
    newtio.c_cc[VTIME] = 0;

    if (tcsetattr(fd, TCSANOW, &newtio) < 0)
    {
        perror("tcsetattr");
        exit(1);
    }

    while (1)
    {
        ret = read(fd, &input_char, 1);
        if (ret < 0)
        {
            perror("read");
            exit(1);
        }

        switch (input_char)
        {
            case 'q':
                close(fd);
                exit(0);
                break;
            case 'w':
                strcpy(command, "forward");
                break;
            case's':
                strcpy(command, "backward");
                break;
            case 'a':
                strcpy(command, "left");
                break;
            case 'd':
                strcpy(command, "right");
                break;
            case 'z':
                strcpy(command, "up");
                break;
            case 'x':
                strcpy(command, "down");
                break;
            default:
                continue;
        }

        ret = write(fd, command, strlen(command));
        if (ret < 0)
        {
            perror("write");
            exit(1);
        }
    }

    return 0;
}