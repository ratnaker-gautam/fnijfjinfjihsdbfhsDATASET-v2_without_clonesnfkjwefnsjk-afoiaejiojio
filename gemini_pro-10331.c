//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <string.h>

#define PORT 8080
#define BACKLOG 10

int main() {
    int sockfd, newsockfd, client_len;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[256];

    // Create a TCP socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Set the socket options
    int opt = 1;
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("Error setting socket options");
        exit(1);
    }

    // Bind the socket to the address and port
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sockfd, BACKLOG) < 0) {
        perror("Error listening for connections");
        exit(1);
    }

    // Accept incoming connections
    while (1) {
        client_len = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &client_len);
        if (newsockfd < 0) {
            perror("Error accepting connection");
            continue;
        }

        // Handle the connection
        while (1) {
            memset(buffer, 0, sizeof(buffer));
            int n = read(newsockfd, buffer, sizeof(buffer));
            if (n < 0) {
                perror("Error reading from socket");
                break;
            } else if (n == 0) {
                // Client has closed the connection
                printf("Client has closed the connection\n");
                break;
            }

            // Process the request
            char *symbol = buffer;
            char *price = strchr(buffer, ',');
            if (!price) {
                // Invalid request
                printf("Invalid request: %s\n", buffer);
                continue;
            }
            *price++ = '\0';

            // Update the stock price
            printf("Updating stock price for %s to %s\n", symbol, price);

            // Send a response back to the client
            memset(buffer, 0, sizeof(buffer));
            sprintf(buffer, "Updated stock price for %s to %s", symbol, price);
            n = write(newsockfd, buffer, sizeof(buffer));
            if (n < 0) {
                perror("Error writing to socket");
                break;
            }
        }

        // Close the connection
        close(newsockfd);
    }

    // Close the socket
    close(sockfd);

    return 0;
}