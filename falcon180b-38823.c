//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>
#include <time.h>

#define BUF_SIZE 1024

void die(const char *s) {
    perror(s);
    exit(1);
}

int main(int argc, char *argv[]) {

    int sockfd, n;
    struct sockaddr_in servaddr;
    char sendbuf[BUF_SIZE], recvbuf[BUF_SIZE];
    const char *cmd = "STAT\r\n";

    // create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1)
        die("socket failed");

    // connect to server
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(110);
    inet_pton(AF_INET, "127.0.0.1", &servaddr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1)
        die("connect failed");

    // login
    sprintf(sendbuf, "USER %s\r\n", getlogin());
    send(sockfd, sendbuf, strlen(sendbuf), 0);

    n = recv(sockfd, recvbuf, BUF_SIZE, 0);
    if (n <= 0)
        die("recv failed");

    printf("Server: %s\n", recvbuf);

    // send command
    send(sockfd, cmd, strlen(cmd), 0);

    // receive response
    n = recv(sockfd, recvbuf, BUF_SIZE, 0);
    if (n <= 0)
        die("recv failed");

    printf("Server: %s\n", recvbuf);

    close(sockfd);
    return 0;
}