//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 1234

int main() {
    int server_fd, new_fd, i, n;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];

    // Create a socket for the server
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Assign a port to the socket
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &n, sizeof(n)) == -1) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        // Accept a connection from a client
        if ((new_fd = accept(server_fd, (struct sockaddr *)&client_addr, (socklen_t*)&n)) == -1) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        // Receive data from the client
        printf("Client connected: %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
        if ((n = recv(new_fd, buffer, 1024, 0)) == -1) {
            perror("recv");
            exit(EXIT_FAILURE);
        }

        // Send data back to the client
        if ((n = send(new_fd, buffer, n, 0)) == -1) {
            perror("send");
            exit(EXIT_FAILURE);
        }

        // Close the connection
        if (close(new_fd) == -1) {
            perror("close");
            exit(EXIT_FAILURE);
        }
    }

    return 0;
}