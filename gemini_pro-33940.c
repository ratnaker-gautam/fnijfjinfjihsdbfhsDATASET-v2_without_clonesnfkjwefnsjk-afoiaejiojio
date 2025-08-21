//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Bind the socket to an address and port
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for connections
    if (listen(sockfd, 5) == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Accept connections
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    int connfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
    if (connfd == -1) {
        perror("accept");
        return EXIT_FAILURE;
    }

    // Read data from the client
    char buffer[1024];
    memset(buffer, 0, sizeof(buffer));
    int n = read(connfd, buffer, sizeof(buffer));
    if (n == -1) {
        perror("read");
        return EXIT_FAILURE;
    }

    // Print the data received from the client
    printf("Received: %s\n", buffer);

    // Write data to the client
    const char *response = "Hello from the server!";
    n = write(connfd, response, strlen(response));
    if (n == -1) {
        perror("write");
        return EXIT_FAILURE;
    }

    // Close the connection
    close(connfd);

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}