//Falcon2-11B DATASET v1.0 Category: Drone Remote Control ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <termios.h>

#define SZ_BUFF 1024

int main()
{
    struct termios tios;
    int fd, fd2, len;
    char c, s[SZ_BUFF];

    fd = open("/dev/ttyUSB0", O_RDWR);
    tcgetattr(fd, &tios);
    tios.c_lflag &= ~(ICANON | ECHO);
    tios.c_iflag &= ~(IXON | IXOFF | IXANY);
    tios.c_oflag &= ~OPOST;
    tcsetattr(fd, TCSANOW, &tios);

    fd2 = open("/dev/video0", O_RDWR);

    while (1)
    {
        len = read(fd, s, SZ_BUFF);
        if (len == -1)
        {
            perror("read");
            exit(EXIT_FAILURE);
        }
        else if (len == 0)
            continue;

        if (s[0] == 'f')
        {
            if (s[1] == 'w')
                fprintf(stderr, "Forward\n");
            else if (s[1] == 'b')
                fprintf(stderr, "Backward\n");
            else if (s[1] == 'l')
                fprintf(stderr, "Left\n");
            else if (s[1] == 'r')
                fprintf(stderr, "Right\n");
            else if (s[1] == 'u')
                fprintf(stderr, "Up\n");
            else if (s[1] == 'd')
                fprintf(stderr, "Down\n");
        }
        else if (s[0] =='s')
        {
            if (s[1] == 'p')
                fprintf(stderr, "Take Picture\n");
            else if (s[1] == 'v')
                fprintf(stderr, "Start Recording\n");
        }
        else if (s[0] == 'q')
        {
            fprintf(stderr, "Quit\n");
            close(fd);
            close(fd2);
            exit(EXIT_SUCCESS);
        }
        else if (s[0] == 'c')
        {
            fprintf(stderr, "Clear Screen\n");
        }
    }
    return 0;
}