//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BACKLOG 10
#define PORT 8080

int main()
{
    // Create socket file descriptor
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Create address struct
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Assign address to socket
    int bind_result = bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr));
    if (bind_result == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Set socket to listen
    int listen_result = listen(server_socket, BACKLOG);
    if (listen_result == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Web server is listening on port %d\n", PORT);

    while (1) {
        // Accept incoming connections
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        int client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &client_len);
        if (client_socket == -1) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        // Read data from client
        char buffer[1024];
        ssize_t bytes_read = read(client_socket, buffer, sizeof(buffer));
        if (bytes_read == -1) {
            perror("read");
            exit(EXIT_FAILURE);
        }

        // Send response to client
        printf("Received %d bytes: %s\n", bytes_read, buffer);
        write(client_socket, buffer, bytes_read);
        close(client_socket);
    }

    return 0;
}