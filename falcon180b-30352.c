//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <ctype.h>

#define BUFFER_SIZE 1024
#define SERVER "localhost"
#define PORT 110

int main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char send_buf[BUFFER_SIZE], recv_buf[BUFFER_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        printf("Error creating socket\n");
        exit(EXIT_FAILURE);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    serv_addr.sin_addr.s_addr = inet_addr(SERVER);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error connecting to server\n");
        exit(EXIT_FAILURE);
    }

    printf("Connected to server\n");

    while (1) {
        memset(send_buf, 0, BUFFER_SIZE);
        memset(recv_buf, 0, BUFFER_SIZE);

        printf("Enter command: ");
        fgets(send_buf, BUFFER_SIZE, stdin);

        if (send(sockfd, send_buf, strlen(send_buf), 0) < 0) {
            printf("Error sending command\n");
            exit(EXIT_FAILURE);
        }

        n = recv(sockfd, recv_buf, BUFFER_SIZE, 0);

        if (n < 0) {
            printf("Error receiving response\n");
            exit(EXIT_FAILURE);
        }

        printf("Server response: %s", recv_buf);
    }

    return 0;
}