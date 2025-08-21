//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>

#define SERVER_PORT 8080
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Socket creation failed\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        printf("Enter a message: ");
        fgets(buffer, BUFFER_SIZE, stdin);
        n = send(sockfd, buffer, strlen(buffer), 0);
        if (n == -1) {
            printf("Send failed\n");
            exit(1);
        }

        n = recv(sockfd, buffer, BUFFER_SIZE, 0);
        if (n == -1) {
            printf("Receive failed\n");
            exit(1);
        }
        printf("Received message: %s\n", buffer);
    }

    close(sockfd);

    return 0;
}