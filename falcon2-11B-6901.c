//Falcon2-11B DATASET v1.0 Category: Building a POP3 Client ; Style: funny
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define MAXLINE 1024

int main() {
    // Open the POP3 server socket
    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd < 0) {
        perror("socket");
        return 1;
    }

    // Create an INADDR_ANY socket address
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(12345);

    // Bind the socket to the specified address
    if (bind(socket_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        return 1;
    }

    // Listen for incoming connections
    if (listen(socket_fd, 5) < 0) {
        perror("listen");
        return 1;
    }

    printf("POP3 server is listening...\n");

    while (1) {
        // Accept an incoming connection
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        int client_socket_fd = accept(socket_fd, (struct sockaddr*)&client_addr, &client_addr_len);
        if (client_socket_fd < 0) {
            perror("accept");
            return 1;
        }

        // Read the client's request
        char request[MAXLINE];
        if (recv(client_socket_fd, request, MAXLINE, 0) <= 0) {
            perror("recv");
            return 1;
        }

        // Process the client's request
        char response[MAXLINE];
        sprintf(response, "POP3 client connected.\n");
        if (send(client_socket_fd, response, strlen(response), 0) < 0) {
            perror("send");
            return 1;
        }

        // Close the client socket
        close(client_socket_fd);
    }

    return 0;
}