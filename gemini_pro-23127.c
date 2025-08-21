//GEMINI-pro DATASET v1.0 Category: Networking ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Bind the socket to an address
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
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

    // Accept a connection
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    int client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
    if (client_sockfd == -1) {
        perror("accept");
        return EXIT_FAILURE;
    }

    // Receive data from the client
    char buffer[1024];
    int n = recv(client_sockfd, buffer, sizeof(buffer), 0);
    if (n == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Send data to the client
    char *response = "Hello world!";
    n = send(client_sockfd, response, strlen(response), 0);
    if (n == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Close the connection
    close(client_sockfd);
    close(sockfd);

    return EXIT_SUCCESS;
}