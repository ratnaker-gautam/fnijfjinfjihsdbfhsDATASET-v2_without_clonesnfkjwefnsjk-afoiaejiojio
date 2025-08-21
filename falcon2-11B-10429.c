//Falcon2-11B DATASET v1.0 Category: Network Ping Test ; Style: imaginative
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <string.h>
#include <stdlib.h>

int main()
{
    // Create a socket
    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd < 0) {
        perror("Error creating socket");
        return 1;
    }

    // Create an INADDR_ANY address
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(12345);

    // Bind the socket to the address
    int bind_result = bind(socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (bind_result < 0) {
        perror("Error binding socket");
        return 1;
    }

    // Listen for incoming connections
    int listen_result = listen(socket_fd, 1);
    if (listen_result < 0) {
        perror("Error listening on socket");
        return 1;
    }

    printf("Listening on socket...\n");

    // Accept incoming connections
    while (1) {
        int client_socket_fd = accept(socket_fd, NULL, NULL);
        if (client_socket_fd < 0) {
            perror("Error accepting client connection");
            return 1;
        }

        // Send a message to the client
        char msg[] = "Hello, client!\n";
        send(client_socket_fd, msg, strlen(msg), 0);

        // Receive a message from the client
        char buffer[1024];
        int msg_size = recv(client_socket_fd, buffer, sizeof(buffer), 0);
        if (msg_size <= 0) {
            perror("Error receiving message from client");
            return 1;
        }
        printf("Received message from client: %s\n", buffer);

        // Close the client socket
        close(client_socket_fd);
    }

    return 0;
}