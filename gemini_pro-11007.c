//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sockfd, newsockfd, len;
    struct sockaddr_in servaddr, cliaddr;
    char buffer[1024];

    // Create a TCP socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    // Accept an incoming connection
    len = sizeof(cliaddr);
    if ((newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &len)) < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    // Receive data from the client
    int num_bytes;
    while ((num_bytes = recv(newsockfd, buffer, sizeof(buffer), 0)) > 0) {
        // Process the data
        printf("Received %d bytes of data\n", num_bytes);

        // Echo the data back to the client
        if (send(newsockfd, buffer, num_bytes, 0) < 0) {
            perror("send failed");
            exit(EXIT_FAILURE);
        }
    }

    // Close the connection
    close(newsockfd);
    close(sockfd);

    return 0;
}