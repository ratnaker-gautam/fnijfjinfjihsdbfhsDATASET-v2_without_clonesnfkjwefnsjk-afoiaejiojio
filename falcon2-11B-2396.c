//Falcon2-11B DATASET v1.0 Category: Drone Remote Control ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <termios.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <sys/ioctl.h>
#include <poll.h>
#include <linux/serial.h>

#define BAUD_RATE 115200

void setBaudRate(int fd, int baudRate) {
    struct termios tty;
    tcgetattr(fd, &tty);
    cfsetispeed(&tty, baudRate);
    cfsetospeed(&tty, baudRate);
    tcsetattr(fd, TCSANOW, &tty);
}

int main() {
    int sockfd, new_fd, nbytes, addrlen;
    struct sockaddr_in server_addr, client_addr;
    struct pollfd poll_fds[1];
    char buffer[1024];
    char *ptr;

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(5000);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        return 1;
    }

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("ERROR connecting");
        return 1;
    }

    setBaudRate(sockfd, BAUD_RATE);

    memset(&client_addr, 0, sizeof(client_addr));
    client_addr.sin_family = AF_INET;
    client_addr.sin_port = htons(5000);
    client_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    new_fd = accept(sockfd, (struct sockaddr *)&client_addr, &addrlen);
    if (new_fd < 0) {
        perror("ERROR accepting connection");
        return 1;
    }

    poll_fds[0].fd = new_fd;
    poll_fds[0].events = POLLIN | POLLHUP | POLLERR;

    while (1) {
        int result = poll(poll_fds, 1, -1);
        if (result < 0) {
            perror("ERROR polling");
            return 1;
        }

        if (poll_fds[0].revents & POLLIN) {
            nbytes = read(new_fd, buffer, sizeof(buffer));
            if (nbytes < 0) {
                perror("ERROR reading from socket");
                return 1;
            }

            ptr = buffer;
            while (*ptr) {
                if (*ptr == '\n') {
                    printf("%s\n", ptr);
                    ptr++;
                    continue;
                }
                printf("%c", *ptr);
                ptr++;
            }
            printf("\n");
        }
    }

    close(new_fd);
    close(sockfd);

    return 0;
}