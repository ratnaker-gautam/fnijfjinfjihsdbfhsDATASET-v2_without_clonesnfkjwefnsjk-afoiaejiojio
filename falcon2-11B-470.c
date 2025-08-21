//Falcon2-11B DATASET v1.0 Category: Drone Remote Control ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <fcntl.h>
#include <string.h>
#include <termios.h>
#include <errno.h>
#include <linux/serial.h>
#include <sys/ioctl.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>

#define BAUD 9600
#define DELAY 0.1

int main() {
    int fd, n;
    char c;
    struct termios oldt, newt;
    struct sockaddr_in servaddr;

    fd = open("/dev/ttyACM0", O_RDWR);
    if (fd < 0) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    tcgetattr(fd, &oldt);
    newt = oldt;
    newt.c_cflag &= ~PARENB;
    newt.c_cflag |= CLOCAL;
    newt.c_cflag |= CS8;
    cfsetispeed(&newt, BAUD);
    cfsetospeed(&newt, BAUD);
    tcflush(fd, TCIFLUSH);
    tcsetattr(fd, TCSANOW, &newt);

    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");
    servaddr.sin_port = htons(8000);

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    char buffer[256];
    int numBytes;

    while (1) {
        c = getchar();
        if (c == '\r') {
            c = getchar();
            if (c == '\n') {
                sprintf(buffer, "command\n");
                write(sockfd, buffer, strlen(buffer));
                memset(buffer, 0, sizeof(buffer));
            }
        } else {
            memset(buffer, 0, sizeof(buffer));
            sprintf(buffer, "%c", c);
            write(sockfd, buffer, 1);
            memset(buffer, 0, sizeof(buffer));
        }
        usleep(DELAY * 1000);
    }

    return 0;
}