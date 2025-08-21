//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define SERVER "localhost"
#define PORT 110
#define USER "user"
#define PASS "pass"

int main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char buff[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error creating socket.\n");
        exit(1);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER, &serv_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error connecting to server.\n");
        exit(1);
    }

    printf("Connected to server.\n");

    char *cmd = "USER ";
    send(sockfd, cmd, strlen(cmd), 0);
    recv(sockfd, buff, 1024, 0);
    printf("Received: %s\n", buff);

    cmd = "PASS ";
    send(sockfd, cmd, strlen(cmd), 0);
    recv(sockfd, buff, 1024, 0);
    printf("Received: %s\n", buff);

    cmd = "LIST";
    send(sockfd, cmd, strlen(cmd), 0);
    recv(sockfd, buff, 1024, 0);
    printf("Received: %s\n", buff);

    close(sockfd);
    return 0;
}