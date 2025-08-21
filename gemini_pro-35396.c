//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>

#define PORT 8080

int main() {
    // Create a socket.
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    // Bind the socket to the port.
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections.
    if (listen(sockfd, 5) == -1) {
        perror("listen");
        exit(1);
    }

    // Accept incoming connections.
    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        int client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_sockfd == -1) {
            perror("accept");
            continue;
        }

        // Handle the connection.
        char request[1024];
        memset(request, 0, sizeof(request));
        if (recv(client_sockfd, request, sizeof(request), 0) == -1) {
            perror("recv");
            close(client_sockfd);
            continue;
        }

        // Parse the request.
        char *method = strtok(request, " ");
        char *path = strtok(NULL, " ");
        char *version = strtok(NULL, "\r\n");

        // Send a response.
        char response[1024];
        memset(response, 0, sizeof(response));
        snprintf(response, sizeof(response), "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<h1>Hello, world!</h1>");
        if (send(client_sockfd, response, strlen(response), 0) == -1) {
            perror("send");
            close(client_sockfd);
            continue;
        }

        // Close the connection.
        close(client_sockfd);
    }

    // Close the socket.
    close(sockfd);

    return 0;
}