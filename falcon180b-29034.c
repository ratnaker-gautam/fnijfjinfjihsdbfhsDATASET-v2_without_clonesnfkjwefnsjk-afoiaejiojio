//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: scientific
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
#define POP3_PORT 110
#define POP3_USER "user"
#define POP3_PASS "password"

int main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char send_buffer[BUFFER_SIZE], recv_buffer[BUFFER_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error creating socket");
        exit(1);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(POP3_PORT);
    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);

    connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));

    printf("Connected to POP3 server\n");

    send(sockfd, "USER ", strlen("USER "), 0);
    send(sockfd, POP3_USER, strlen(POP3_USER), 0);
    send(sockfd, "\r\n", strlen("\r\n"), 0);

    recv(sockfd, recv_buffer, BUFFER_SIZE, 0);
    printf("Received: %s", recv_buffer);

    send(sockfd, "PASS ", strlen("PASS "), 0);
    send(sockfd, POP3_PASS, strlen(POP3_PASS), 0);
    send(sockfd, "\r\n", strlen("\r\n"), 0);

    recv(sockfd, recv_buffer, BUFFER_SIZE, 0);
    printf("Received: %s", recv_buffer);

    send(sockfd, "LIST", strlen("LIST"), 0);
    send(sockfd, "\r\n", strlen("\r\n"), 0);

    recv(sockfd, recv_buffer, BUFFER_SIZE, 0);
    printf("Received: %s", recv_buffer);

    close(sockfd);
    return 0;
}