//MISTRAL-7B DATASET v1.0 Category: TCP/IP Programming ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAXLINE 1024

int main() {
    int sockfd, newsockfd, client_sockfd;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[MAXLINE];
    int n;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sockfd, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Listening on port %d...\n", PORT);

    while (1) {
        if ((client_sockfd = accept(sockfd, (struct sockaddr *)&client, &client_len)) < 0) {
            perror("accept failed");
            continue;
        }

        printf("Accepted connection from %s:%d\n",
               inet_ntoa(client.sin_addr), ntohs(client.sin_port));

        while ((n = read(client_sockfd, buffer, MAXLINE)) > 0) {
            printf("Received: %s", buffer);
            write(client_sockfd, buffer, strlen(buffer));
        }

        if (n < 0) {
            perror("Error reading from socket");
            close(client_sockfd);
            continue;
        }

        close(client_sockfd);
    }

    close(sockfd);
    return 0;
}