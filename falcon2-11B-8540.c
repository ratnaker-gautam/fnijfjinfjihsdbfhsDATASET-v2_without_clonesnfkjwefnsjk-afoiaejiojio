//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main()
{
    // Create a socket
    int socket_fd;
    socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd < 0)
    {
        printf("Error creating socket\n");
        return -1;
    }

    // Create a server socket
    struct sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(1234);
    if (bind(socket_fd, (struct sockaddr *)&server, sizeof(server)) < 0)
    {
        printf("Error binding to port 1234\n");
        return -1;
    }

    // Listen for incoming connections
    listen(socket_fd, 5);
    printf("Waiting for connection...\n");

    // Accept incoming connection
    int client_socket_fd;
    client_socket_fd = accept(socket_fd, NULL, NULL);
    if (client_socket_fd < 0)
    {
        printf("Error accepting connection\n");
        return -1;
    }

    // Receive data from client
    char buffer[1024];
    int bytes_received = recv(client_socket_fd, buffer, sizeof(buffer), 0);
    if (bytes_received < 0)
    {
        printf("Error receiving data\n");
        return -1;
    }
    printf("Received message: %s\n", buffer);

    // Send a response to the client
    char response[1024];
    strcpy(response, "Hello from server");
    send(client_socket_fd, response, strlen(response), 0);

    // Close the connection
    close(client_socket_fd);

    // Clean up
    close(socket_fd);

    return 0;
}