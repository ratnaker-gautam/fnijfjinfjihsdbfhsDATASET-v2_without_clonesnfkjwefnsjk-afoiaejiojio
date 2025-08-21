//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char sendline[BUFFER_SIZE];
    char recvline[BUFFER_SIZE];

    if (argc!= 4) {
        printf("Usage:./pop3_client <server_ip> <username> <password>\n");
        exit(1);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error opening socket\n");
        exit(1);
    }

    memset(&serv_addr, '0', sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(110);
    inet_pton(AF_INET, argv[1], &serv_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    sprintf(sendline, "USER %s\r\n", argv[2]);
    send(sockfd, sendline, strlen(sendline), 0);

    n = recv(sockfd, recvline, BUFFER_SIZE, 0);
    if (n < 0) {
        printf("Error receiving from server\n");
        exit(1);
    }

    printf("Received: %s", recvline);

    sprintf(sendline, "PASS %s\r\n", argv[3]);
    send(sockfd, sendline, strlen(sendline), 0);

    n = recv(sockfd, recvline, BUFFER_SIZE, 0);
    if (n < 0) {
        printf("Error receiving from server\n");
        exit(1);
    }

    printf("Received: %s", recvline);

    close(sockfd);

    return 0;
}