//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

#define SERVER "localhost"
#define PORT 25
#define BUFFER_SIZE 1024

int main() {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char send_buffer[BUFFER_SIZE];
    char recv_buffer[BUFFER_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error: Unable to create socket\n");
        exit(1);
    }

    printf("Connecting to %s on port %d\n", SERVER, PORT);
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER, &serv_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error: Unable to connect to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    while (1) {
        memset(send_buffer, 0, BUFFER_SIZE);
        memset(recv_buffer, 0, BUFFER_SIZE);

        printf("Enter message to send: ");
        fgets(send_buffer, BUFFER_SIZE, stdin);

        n = send(sockfd, send_buffer, strlen(send_buffer), 0);
        if (n < 0) {
            printf("Error: Unable to send message\n");
            exit(1);
        }

        n = recv(sockfd, recv_buffer, BUFFER_SIZE, 0);
        if (n < 0) {
            printf("Error: Unable to receive response\n");
            exit(1);
        }

        printf("Server response: %s\n", recv_buffer);
    }

    close(sockfd);
    return 0;
}