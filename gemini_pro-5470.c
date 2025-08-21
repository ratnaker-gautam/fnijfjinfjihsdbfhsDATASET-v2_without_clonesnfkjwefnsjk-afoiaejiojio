//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8080

int main() {
    int serverfd, clientfd;
    struct sockaddr_in server, client;

    serverfd = socket(AF_INET, SOCK_STREAM, 0);
    if (serverfd < 0) {
        perror("Socket creation failed");
        return EXIT_FAILURE;
    }

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    if (bind(serverfd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Socket binding failed");
        return EXIT_FAILURE;
    }

    if (listen(serverfd, 5) < 0) {
        perror("Listen failed");
        return EXIT_FAILURE;
    }

    while (1) {
        clientfd = accept(serverfd, (struct sockaddr *)&client, (socklen_t *)&client);
        if (clientfd < 0) {
            perror("Accept failed");
            return EXIT_FAILURE;
        }

        char buffer[256];
        recv(clientfd, buffer, sizeof(buffer), 0);

        printf("Message: %s\n", buffer);

        close(clientfd);
    }

    close(serverfd);

    return EXIT_SUCCESS;
}