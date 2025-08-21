//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: peaceful
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define PORT 8080

int main() {

    // Create a TCP socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Bind the socket to the address and port
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for connections
    if (listen(sockfd, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // Accept connections
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    int client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
    if (client_sockfd == -1) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    // Send a welcome message
    const char *welcome_msg = "Welcome to the chat server!\n";
    if (send(client_sockfd, welcome_msg, strlen(welcome_msg), 0) == -1) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive messages from the client and echo them back
    char buffer[1024];
    while (1) {
        memset(buffer, 0, sizeof(buffer));
        if (recv(client_sockfd, buffer, sizeof(buffer), 0) == -1) {
            perror("recv");
            exit(EXIT_FAILURE);
        }

        if (strcmp(buffer, ":q") == 0) {
            // Client has sent the quit command, so close the connection
            if (send(client_sockfd, "Goodbye!\n", strlen("Goodbye!\n"), 0) == -1) {
                perror("send");
            }
            close(client_sockfd);
            break;
        }

        // Echo the message back to the client
        if (send(client_sockfd, buffer, strlen(buffer), 0) == -1) {
            perror("send");
            exit(EXIT_FAILURE);
        }
    }

    // Close the sockets
    close(client_sockfd);
    close(sockfd);

    return 0;
}