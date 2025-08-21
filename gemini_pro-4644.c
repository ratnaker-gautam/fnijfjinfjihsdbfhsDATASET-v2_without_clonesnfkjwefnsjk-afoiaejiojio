//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    // Create a socket.
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Bind the socket to an address.
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(8080);
    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections.
    if (listen(sockfd, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // Accept an incoming connection.
    int newsockfd = accept(sockfd, NULL, NULL);
    if (newsockfd == -1) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    // Receive data from the client.
    char buffer[1024];
    memset(buffer, 0, sizeof(buffer));
    int n = recv(newsockfd, buffer, sizeof(buffer), 0);
    if (n == -1) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // Process the data.
    printf("Received data: %s\n", buffer);

    // Send data back to the client.
    char response[] = "Hello world!";
    n = send(newsockfd, response, strlen(response), 0);
    if (n == -1) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Close the connection.
    close(newsockfd);
    close(sockfd);

    return 0;
}