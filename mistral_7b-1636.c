//MISTRAL-7B DATASET v1.0 Category: TCP/IP Programming ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int sockfd, newsockfd, client_sockfd;
    struct sockaddr_in server, client;
    socklen_t client_len;
    char buffer[BUFFER_SIZE];

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 1);
    printf("Listening on port %d...\n", PORT);

    while (1) {
        client_len = sizeof(client);
        client_sockfd = accept(sockfd, (struct sockaddr *)&client, &client_len);

        if (client_sockfd < 0) {
            perror("accept");
            continue;
        }

        printf("Accepted connection from %s:%d\n",
               inet_ntoa(client.sin_addr),
               ntohs(client.sin_port));

        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(client_sockfd, buffer, BUFFER_SIZE - 1, 0);

        if (bytes_received <= 0) {
            perror("recv");
            close(client_sockfd);
            continue;
        }

        printf("Received %d bytes: %s\n", bytes_received, buffer);

        send(client_sockfd, buffer, bytes_received, 0);
        close(client_sockfd);
    }

    close(sockfd);
    return EXIT_SUCCESS;
}