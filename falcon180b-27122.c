//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 21
#define BUFFER_SIZE 1024

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char send_buffer[BUFFER_SIZE];
    char recv_buffer[BUFFER_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error: Failed to create socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error: Failed to connect to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    while (1) {
        memset(send_buffer, 0, BUFFER_SIZE);
        printf("Enter command: ");
        fgets(send_buffer, BUFFER_SIZE, stdin);

        if (send(sockfd, send_buffer, strlen(send_buffer), 0) < 0) {
            printf("Error: Failed to send command\n");
            exit(1);
        }

        memset(recv_buffer, 0, BUFFER_SIZE);
        if (recv(sockfd, recv_buffer, BUFFER_SIZE, 0) < 0) {
            printf("Error: Failed to receive response\n");
            exit(1);
        }

        printf("Server response: %s", recv_buffer);
    }

    close(sockfd);
    return 0;
}