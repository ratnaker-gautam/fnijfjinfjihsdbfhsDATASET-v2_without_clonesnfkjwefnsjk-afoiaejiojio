//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080

int main()
{
    // Variables for server and client sockets
    int server_socket;
    int client_socket;
    socklen_t client_addr_len;

    // Buffers for messages
    char buffer[256];
    char response[256];

    // Structures for server and client addresses
    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr;

    // Create the server socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0)
    {
        perror("Could not create server socket");
        return -1;
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind the server socket to the address
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Could not bind server socket to address");
        return -1;
    }

    // Listen for incoming connections
    if (listen(server_socket, 5) < 0)
    {
        perror("Could not listen for incoming connections");
        return -1;
    }

    printf("Server is now listening on port %d\n", PORT);

    // Accept an incoming connection
    client_addr_len = sizeof(client_addr);
    client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
    if (client_socket < 0)
    {
        perror("Could not accept incoming connection");
        return -1;
    }

    printf("Connection established with client %s:%u\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    // Send a greeting message to the client
    strcpy(response, "Hello, client! What's your name?");
    if (send(client_socket, response, strlen(response), 0) < 0)
    {
        perror("Could not send greeting message to client");
        return -1;
    }

    // Receive the client's name
    if (recv(client_socket, buffer, sizeof(buffer), 0) < 0)
    {
        perror("Could not receive client's name");
        return -1;
    }

    // Print the client's name
    printf("Client's name: %s\n", buffer);

    // Send a response message to the client
    strcpy(response, "Nice to meet you, ");
    strcat(response, buffer);
    if (send(client_socket, response, strlen(response), 0) < 0)
    {
        perror("Could not send response message to client");
        return -1;
    }

    // Close the client socket
    close(client_socket);

    // Close the server socket
    close(server_socket);

    return 0;
}