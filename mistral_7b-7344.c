//MISTRAL-7B DATASET v1.0 Category: Networking ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int main() {
    int sockfd, newsockfd, client_sockfd;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);

    // Socket creation and verification
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
        error("ERROR opening socket");
    printf("Socket created\n");

    // Prepare the sockaddr_in structure
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the socket with the specified address and port
    if (bind(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0)
        error("ERROR on binding");
    printf("Socket bound to %d.%d.%d.%d:%d\n",
           (server.sin_addr.s_addr & 0xFF),
           (server.sin_addr.s_addr & 0xFF00) >> 8,
           (server.sin_addr.s_addr & 0xFF0000) >> 16,
           (server.sin_addr.s_addr & 0xFF000000) >> 24,
           PORT);

    // Listen for incoming connections
    listen(sockfd, 3);

    // Accept incoming connection
    client_sockfd = accept(sockfd, (struct sockaddr *)&client, &client_len);
    if (client_sockfd < 0)
        error("ERROR on acceptance");
    printf("Connection accepted from %d.%d.%d.%d:%d\n",
           (client.sin_addr.s_addr & 0xFF),
           (client.sin_addr.s_addr & 0xFF00) >> 8,
           (client.sin_addr.s_addr & 0xFF0000) >> 16,
           (client.sin_addr.s_addr & 0xFF000000) >> 24,
           client.sin_port);

    char buffer[BUFFER_SIZE];
    int read_size;

    // Read data from client and write to console
    while ((read_size = recv(client_sockfd, buffer, BUFFER_SIZE, 0)) > 0) {
        printf("Received: %s", buffer);
        send(client_sockfd, buffer, strlen(buffer), 0);
    }

    if (read_size == 0)
        error("Client disconnected");

    close(client_sockfd);
    close(sockfd);

    return 0;
}