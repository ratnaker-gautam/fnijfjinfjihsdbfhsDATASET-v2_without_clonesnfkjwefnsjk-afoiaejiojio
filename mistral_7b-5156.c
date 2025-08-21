//MISTRAL-7B DATASET v1.0 Category: Socket programming ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
    int port = 8080;
    int sockfd, newsockfd, client_sockfd;
    struct sockaddr_in server, client;
    socklen_t clilen;
    char buffer[1024];

    // Init server socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(EXIT_FAILURE);
    }

    // Configure server settings
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(port);

    // Bind server to the port
    if (bind(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("ERROR binding socket");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    listen(sockfd, 5);

    printf("Shocked server is running on port %d...\n", port);

    while (1) {
        // Accept new connection
        clilen = sizeof(client);
        client_sockfd = accept(sockfd, (struct sockaddr *)&client, &clilen);
        if (client_sockfd < 0) {
            perror("ERROR accepting connection");
            continue;
        }

        // Read data from client
        memset(buffer, 0, sizeof(buffer));
        read(client_sockfd, buffer, sizeof(buffer) - 1);

        // Shocking response
        strcat(buffer, "Wow, you really sent that?\n");
        strcat(buffer, "Here's what you sent back to you:\n");
        strcat(buffer, buffer);

        // Send data back to client
        write(client_sockfd, buffer, strlen(buffer) + 1);

        // Close client connection
        close(client_sockfd);
    }

    close(sockfd);
    return 0;
}