//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFSIZE 1024

int main() {
    int sockfd, newsockfd, clientlen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFSIZE];

    // Create a socket.
    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    // Bind the socket to an address.
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);
    bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr));

    // Listen for connections.
    listen(sockfd, 5);

    // Accept a connection.
    clientlen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clientlen);

    // Read data from the client.
    while (1) {
        bzero(buffer, BUFSIZE);
        recv(newsockfd, buffer, BUFSIZE, 0);
        if (strcmp(buffer, "quit") == 0) {
            break;
        }
        printf("Received: %s", buffer);

        // Write data to the client.
        bzero(buffer, BUFSIZE);
        strcpy(buffer, "Hello, world!");
        send(newsockfd, buffer, strlen(buffer), 0);
    }

    // Close the connection.
    close(newsockfd);
    close(sockfd);

    return 0;
}