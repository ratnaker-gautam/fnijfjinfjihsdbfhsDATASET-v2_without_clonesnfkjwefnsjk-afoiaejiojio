//Falcon2-11B DATASET v1.0 Category: Simple HTTP Proxy ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT 8080

int main() {
    int sockfd, newsockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];

    printf("Starting up the proxy server...\n");

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Assign port number
    portno = PORT;

    // Assign server address
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    // Bind socket to the server address
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    listen(sockfd, 5);
    printf("Proxy server is ready to receive requests...\n");

    while (1) {
        // Accept a connection
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, (socklen_t *) &portno);
        if (newsockfd < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        // Read request from client
        bzero(buffer, 1024);
        read(newsockfd, buffer, 1024);
        printf("Request received from client: %s\n", buffer);

        // Forward request to server
        int serverfd = socket(AF_INET, SOCK_STREAM, 0);
        if (serverfd < 0) {
            perror("socket failed");
            exit(EXIT_FAILURE);
        }

        bzero((char *) &serv_addr, sizeof(serv_addr));
        serv_addr.sin_family = AF_INET;
        serv_addr.sin_port = htons(portno);
        inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);

        connect(serverfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr));
        write(serverfd, buffer, strlen(buffer));

        // Read response from server
        bzero(buffer, 1024);
        read(serverfd, buffer, 1024);
        printf("Response from server: %s\n", buffer);

        // Send response back to client
        write(newsockfd, buffer, strlen(buffer));

        // Close connection
        close(serverfd);
        close(newsockfd);
        printf("Connection closed.\n");
    }

    close(sockfd);
    return 0;
}