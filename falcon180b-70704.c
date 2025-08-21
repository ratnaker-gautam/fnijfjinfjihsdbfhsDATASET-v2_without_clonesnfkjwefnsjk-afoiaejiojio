//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <time.h>

#define BUFFER_SIZE 1024
#define USERNAME "your_username"
#define PASSWORD "your_password"

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char send_buffer[BUFFER_SIZE], recv_buffer[BUFFER_SIZE];
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(110);
    server_addr.sin_addr.s_addr = inet_addr("pop3.example.com");

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    printf("Connected to POP3 server\n");

    sprintf(send_buffer, "USER %s\r\n", USERNAME);
    send(sockfd, send_buffer, strlen(send_buffer), 0);

    n = recv(sockfd, recv_buffer, BUFFER_SIZE, 0);
    if (n <= 0) {
        perror("recv failed");
        exit(EXIT_FAILURE);
    }

    printf("Received: %s", recv_buffer);

    sprintf(send_buffer, "PASS %s\r\n", PASSWORD);
    send(sockfd, send_buffer, strlen(send_buffer), 0);

    n = recv(sockfd, recv_buffer, BUFFER_SIZE, 0);
    if (n <= 0) {
        perror("recv failed");
        exit(EXIT_FAILURE);
    }

    printf("Received: %s", recv_buffer);

    sprintf(send_buffer, "LIST\r\n");
    send(sockfd, send_buffer, strlen(send_buffer), 0);

    n = recv(sockfd, recv_buffer, BUFFER_SIZE, 0);
    if (n <= 0) {
        perror("recv failed");
        exit(EXIT_FAILURE);
    }

    printf("Received: %s", recv_buffer);

    close(sockfd);
    return 0;
}