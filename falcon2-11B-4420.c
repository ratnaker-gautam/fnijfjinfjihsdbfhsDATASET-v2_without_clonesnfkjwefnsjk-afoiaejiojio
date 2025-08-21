//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>
#include <netinet/in.h>

#define PORT 8080

void handle_client(int sockfd, struct sockaddr_in client_addr) {
    char buffer[1024];
    ssize_t bytes_received;

    while ((bytes_received = recv(sockfd, buffer, sizeof(buffer), 0)) > 0) {
        printf("Received message: %s\n", buffer);
        printf("Responding with 'Hello, World!'...\n");
        send(sockfd, "Hello, World!", strlen("Hello, World!"), 0);
        memset(buffer, 0, sizeof(buffer));
    }
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr;
    socklen_t client_addr_len;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Failed to create socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Failed to bind socket");
        exit(1);
    }

    if (listen(sockfd, 3) < 0) {
        perror("Failed to listen");
        exit(1);
    }

    while (1) {
        client_addr_len = sizeof(client_addr);
        if ((sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len)) < 0) {
            perror("Failed to accept connection");
            exit(1);
        }

        printf("Connected by client (%s, %d)\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        handle_client(sockfd, client_addr);
    }
}