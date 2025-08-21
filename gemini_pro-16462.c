//GEMINI-pro DATASET v1.0 Category: Networking ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define MAXLINE 1024

int main() {
    int sockfd, newsockfd, valread;
    struct sockaddr_in servaddr, cliaddr;
    char buffer[MAXLINE];
    const char *hello = "Hello from server";

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set socket options
    int enable = 1;
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &enable, sizeof(int)) < 0) {
        perror("setsockopt failed");
        exit(EXIT_FAILURE);
    }

    // Bind the socket to the address and port
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    // Accept incoming connections
    int addrlen = sizeof(cliaddr);
    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &addrlen);
        if (newsockfd < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        // Read the message from the client
        valread = read(newsockfd, buffer, MAXLINE);
        if (valread == 0) {
            perror("client disconnected");
            close(newsockfd);
            continue;
        } else if (valread < 0) {
            perror("read failed");
            close(newsockfd);
            continue;
        }

        // Process the message and send a response
        buffer[valread] = '\0';
        printf("Received message from client: %s\n", buffer);
        send(newsockfd, hello, strlen(hello), 0);

        // Close the connection
        close(newsockfd);
    }

    // Close the server socket
    close(sockfd);
    return 0;
}