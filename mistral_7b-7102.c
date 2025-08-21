//MISTRAL-7B DATASET v1.0 Category: Networking ; Style: interoperable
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
    exit(1);
}

int main() {
    int sockfd, newsockfd, client_sockfd;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
        error("ERROR opening socket");

    // Configure settings for the socket
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Bind the socket to the specified address and port
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
        error("ERROR on binding");

    // Listen for incoming connections
    listen(sockfd, 3);

    // Accept a new connection
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
    if (newsockfd < 0)
        error("ERROR on acceptance");

    // Fork off a new process for the new connection
    client_sockfd = fork();

    if (client_sockfd < 0) {
        error("ERROR on forking");
    }

    // Parent process
    if (client_sockfd > 0) {
        close(newsockfd); // Close the new socket
        printf("New connection accepted from %s:%d\n",
            inet_ntoa(cli_addr.sin_addr), cli_addr.sin_port);

        // Continue listening for new connections
        while (1) {
            clilen = sizeof(cli_addr);
            newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
            if (newsockfd < 0)
                error("ERROR on acceptance");
            printf("New connection accepted from %s:%d\n",
                inet_ntoa(cli_addr.sin_addr), cli_addr.sin_port);
            close(newsockfd);
        }
    }

    // Child process
    else {
        close(sockfd); // Close listening socket

        // Receive data from client
        char buffer[BUFFER_SIZE];
        int read_size;

        while ((read_size = recv(newsockfd, buffer, BUFFER_SIZE, 0)) > 0) {
            printf("Received %d bytes from client: %s\n", read_size, buffer);
            send(newsockfd, buffer, strlen(buffer), 0);
        }

        // Close the socket and terminate
        close(newsockfd);
        exit(0);
    }

    return 0;
}