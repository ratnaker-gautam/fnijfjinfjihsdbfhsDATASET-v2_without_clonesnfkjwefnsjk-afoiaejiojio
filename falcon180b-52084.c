//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUFFER_SIZE 1024
#define PORT 25

void main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char send_buffer[BUFFER_SIZE];
    char receive_buffer[BUFFER_SIZE];
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_addr.sin_port = htons(PORT);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    while (1) {
        printf("Enter command: ");
        fgets(send_buffer, BUFFER_SIZE, stdin);

        n = send(sockfd, send_buffer, strlen(send_buffer), 0);

        if (n < 0) {
            printf("Error sending message\n");
            exit(1);
        }

        memset(receive_buffer, 0, BUFFER_SIZE);

        n = recv(sockfd, receive_buffer, BUFFER_SIZE, 0);

        if (n < 0) {
            printf("Error receiving message\n");
            exit(1);
        }

        printf("Received message: %s", receive_buffer);
    }

    close(sockfd);
}