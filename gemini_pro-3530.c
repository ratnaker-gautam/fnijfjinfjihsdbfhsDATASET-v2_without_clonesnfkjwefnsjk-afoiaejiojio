//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#define PORT 110

int main() {
    int sockfd;
    struct sockaddr_in servaddr;
    char recvline[1024];

    // create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(1);
    }

    // set the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");
    servaddr.sin_port = htons(PORT);

    // connect to the server
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("connect");
        exit(1);
    }

    // receive the greeting
    if (recv(sockfd, recvline, sizeof(recvline), 0) < 0) {
        perror("recv");
        exit(1);
    }
    printf("%s\n", recvline);

    // send the USER command
    if (send(sockfd, "USER username\r\n", strlen("USER username\r\n"), 0) < 0) {
        perror("send");
        exit(1);
    }

    // receive the response
    if (recv(sockfd, recvline, sizeof(recvline), 0) < 0) {
        perror("recv");
        exit(1);
    }
    printf("%s\n", recvline);

    // send the PASS command
    if (send(sockfd, "PASS password\r\n", strlen("PASS password\r\n"), 0) < 0) {
        perror("send");
        exit(1);
    }

    // receive the response
    if (recv(sockfd, recvline, sizeof(recvline), 0) < 0) {
        perror("recv");
        exit(1);
    }
    printf("%s\n", recvline);

    // send the LIST command
    if (send(sockfd, "LIST\r\n", strlen("LIST\r\n"), 0) < 0) {
        perror("send");
        exit(1);
    }

    // receive the response
    while (recv(sockfd, recvline, sizeof(recvline), 0) > 0) {
        printf("%s\n", recvline);
    }

    // send the QUIT command
    if (send(sockfd, "QUIT\r\n", strlen("QUIT\r\n"), 0) < 0) {
        perror("send");
        exit(1);
    }

    // close the socket
    close(sockfd);

    return 0;
}