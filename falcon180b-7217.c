//Falcon-180B DATASET v1.0 Category: Port Scanner ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_PORTS 65535
#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char send_buf[BUF_SIZE], recv_buf[BUF_SIZE];
    int opt = 1;
    int max_fd;
    fd_set read_fds;

    FD_ZERO(&read_fds);

    if (argc!= 4) {
        printf("Usage: %s <IP Address> <Start Port> <End Port>\n", argv[0]);
        exit(1);
    }

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(1);
    }

    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(argv[1]);
    serv_addr.sin_port = htons(atoi(argv[2]));

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect failed");
        exit(1);
    }

    for (n = atoi(argv[2]); n <= atoi(argv[3]); n++) {
        FD_SET(n, &read_fds);
        max_fd = n;
    }

    while (1) {
        read_fds = read_fds;
        if (select(max_fd + 1, &read_fds, NULL, NULL, NULL) < 0) {
            perror("select");
            exit(1);
        }

        for (n = atoi(argv[2]); n <= atoi(argv[3]); n++) {
            if (FD_ISSET(n, &read_fds)) {
                sprintf(send_buf, "Port %d is open.\n", n);
                send(sockfd, send_buf, strlen(send_buf), 0);
            }
        }
    }

    return 0;
}