//Falcon2-11B DATASET v1.0 Category: Drone Remote Control ; Style: innovative
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>

int main() {
    int fd = open("/dev/ttyACM0", O_RDWR | O_NOCTTY | O_NONBLOCK);
    if (fd == -1) {
        printf("Failed to open /dev/ttyACM0\n");
        return 1;
    }

    struct termios tty;
    memset(&tty, 0, sizeof(tty));
    tcgetattr(fd, &tty);
    tty.c_cflag |= (CLOCAL | CREAD);
    tty.c_cflag &= ~PARENB;
    tty.c_cflag &= ~CSTOPB;
    tty.c_cflag &= ~CSIZE;
    tty.c_cflag |= CS8;
    tty.c_iflag &= ~(IXON | IXOFF | IXANY);
    tty.c_iflag &= ~(INPCK | ISTRIP);
    tty.c_iflag &= ~(IXON | IXOFF | IXANY);
    tty.c_iflag &= ~(INPCK | ISTRIP);
    tty.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);
    tty.c_oflag &= ~OPOST;
    tcsetattr(fd, TCSANOW, &tty);

    unsigned char c;
    while (1) {
        read(fd, &c, 1);
        if (c == 'q') {
            printf("Drone Remote Control\n");
            break;
        } else if (c == 'a') {
            printf("Drone moved forward\n");
        } else if (c == 'd') {
            printf("Drone moved backward\n");
        } else if (c == 'w') {
            printf("Drone moved up\n");
        } else if (c =='s') {
            printf("Drone moved down\n");
        } else if (c == 'r') {
            printf("Drone turned right\n");
        } else if (c == 'f') {
            printf("Drone turned left\n");
        } else if (c == 'z') {
            printf("Drone hovered\n");
        } else if (c == 'x') {
            printf("Drone landed\n");
        }
    }
    close(fd);
    return 0;
}