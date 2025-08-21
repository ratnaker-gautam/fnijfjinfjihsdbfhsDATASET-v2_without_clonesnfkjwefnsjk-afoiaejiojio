//GEMINI-pro DATASET v1.0 Category: Networking ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sockfd, newsockfd, valread;
    struct sockaddr_in servaddr, cliaddr;
    socklen_t addrlen = sizeof(cliaddr);
    char buffer[1024] = {0};

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket() failed");
        return -1;
    }

    // Set socket options
    int opt = 1;
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt() failed");
        return -1;
    }

    // Initialize server address
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind() failed");
        return -1;
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        perror("listen() failed");
        return -1;
    }

    // Accept incoming connections indefinitely
    while (1) {
        // Accept a connection
        if ((newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &addrlen)) < 0) {
            perror("accept() failed");
            continue;
        }

        // Read the message from the client
        valread = read(newsockfd, buffer, sizeof(buffer));
        if (valread < 0) {
            perror("read() failed");
            close(newsockfd);
            continue;
        }

        // Echo the message back to the client
        if (write(newsockfd, buffer, strlen(buffer)) < 0) {
            perror("write() failed");
            close(newsockfd);
            continue;
        }

        // Close the connection
        close(newsockfd);
    }

    // Close the socket
    close(sockfd);

    return 0;
}