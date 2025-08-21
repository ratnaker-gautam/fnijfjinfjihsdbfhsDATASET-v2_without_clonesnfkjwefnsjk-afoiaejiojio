//GEMINI-pro DATASET v1.0 Category: Firewall ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <errno.h>

#define PORT 8080

int main() {
    int sockfd, newsockfd, bytes, err;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t cli_len;
    char buffer[256];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Set server address
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for connections
    listen(sockfd, 5);
    cli_len = sizeof(cli_addr);

    // Accept connections
    newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &cli_len);
    if (newsockfd < 0) {
        perror("Error accepting connection");
        exit(1);
    }

    // Receive data from the client
    while ((bytes = recv(newsockfd, buffer, sizeof(buffer), 0)) > 0) {
        // Check if the data is a request to connect to a specific port
        if (strncmp(buffer, "CONNECT", 7) == 0) {
            // Extract the port number from the request
            int port = atoi(buffer + 7);

            // Create a socket to connect to the specified port
            int sockfd2 = socket(AF_INET, SOCK_STREAM, 0);
            if (sockfd2 < 0) {
                perror("Error creating socket");
                exit(1);
            }

            // Set the server address for the new socket
            struct sockaddr_in serv_addr2;
            bzero((char *) &serv_addr2, sizeof(serv_addr2));
            serv_addr2.sin_family = AF_INET;
            serv_addr2.sin_addr.s_addr = cli_addr.sin_addr.s_addr;  // Use the client's IP address
            serv_addr2.sin_port = htons(port);

            // Connect to the specified port
            if (connect(sockfd2, (struct sockaddr *) &serv_addr2, sizeof(serv_addr2)) < 0) {
                perror("Error connecting to port");
                exit(1);
            }

            // Send a success message to the client
            send(newsockfd, "OK", 2, 0);

            // Forward data between the client and the specified port
            while ((bytes = recv(newsockfd, buffer, sizeof(buffer), 0)) > 0) {
                send(sockfd2, buffer, bytes, 0);
            }

            // Close the connection to the specified port
            close(sockfd2);
        } else {
            // Send an error message to the client
            send(newsockfd, "ERROR", 5, 0);
        }
    }

    // Close the connection with the client
    close(newsockfd);
    close(sockfd);

    return 0;
}