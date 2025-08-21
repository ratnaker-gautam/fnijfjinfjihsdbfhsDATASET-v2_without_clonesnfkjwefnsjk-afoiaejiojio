//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 12345
#define MAX_MESSAGE_SIZE 1024

int main() {
    int sockfd, numbytes;
    struct sockaddr_in server;
    struct sockaddr_in client;
    char buffer[MAX_MESSAGE_SIZE];
    int client_sockfd;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    memset((char *) &server, '0', sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &server, sizeof(server)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    if (listen(sockfd, 3) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    if ((client_sockfd = accept(sockfd, (struct sockaddr *) &client, (socklen_t *) &numbytes)) == -1) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    while (1) {
        numbytes = recv(client_sockfd, buffer, MAX_MESSAGE_SIZE, 0);

        if (numbytes == -1) {
            perror("recv");
            exit(EXIT_FAILURE);
        }

        printf("%s\n", buffer);

        numbytes = send(client_sockfd, buffer, MAX_MESSAGE_SIZE, 0);

        if (numbytes == -1) {
            perror("send");
            exit(EXIT_FAILURE);
        }

        printf("Sent: %s\n", buffer);
    }

    return 0;
}