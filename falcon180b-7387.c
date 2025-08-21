//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define BUFFER_SIZE 1024
#define PORT 21
#define USER "username"
#define PASS "password"

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in serveraddr;
    int opt = 1;
    char *command = "USER username\r\n";
    char *password = "PASS password\r\n";
    char buffer[BUFFER_SIZE];

    if (argc < 2) {
        printf("Usage: %s <IP_address>\n", argv[0]);
        exit(0);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    serveraddr.sin_family = AF_INET;
    serveraddr.sin_addr.s_addr = inet_addr(argv[1]);
    serveraddr.sin_port = htons(PORT);

    if (connect(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    send(sockfd, command, strlen(command), 0);
    send(sockfd, password, strlen(password), 0);

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes = recv(sockfd, buffer, BUFFER_SIZE, 0);
        if (bytes <= 0) {
            printf("Error receiving data\n");
            exit(1);
        }
        printf("%s", buffer);
    }

    close(sockfd);
    return 0;
}