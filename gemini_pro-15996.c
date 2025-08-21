//GEMINI-pro DATASET v1.0 Category: Networking ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sockfd, newsockfd, addrlen;
    struct sockaddr_in servaddr, cliaddr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Configure the socket address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(PORT);

    // Bind the socket to the address
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Accept incoming connections
    addrlen = sizeof(cliaddr);
    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &addrlen);
        if (newsockfd == -1) {
            perror("accept");
            continue;
        }

        // Handle the connection
        char buffer[1024];
        int n;
        while ((n = read(newsockfd, buffer, sizeof(buffer))) > 0) {
            // Process the received data
            printf("Received: %s", buffer);

            // Send a response
            char response[] = "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\n\r\nHello from the server\r\n";
            if (write(newsockfd, response, strlen(response)) == -1) {
                perror("write");
                return EXIT_FAILURE;
            }
        }

        // Close the connection
        close(newsockfd);
    }

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}