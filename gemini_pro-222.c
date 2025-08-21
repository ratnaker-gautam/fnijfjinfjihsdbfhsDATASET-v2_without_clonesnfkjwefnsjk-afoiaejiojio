//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main()
{
    // Create a server socket
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0)
    {
        perror("Error creating server socket");
        return EXIT_FAILURE;
    }

    // Set the server address and port
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(8888);

    // Bind the server socket to the address and port
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0)
    {
        perror("Error binding server socket");
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(server_socket, 5) < 0)
    {
        perror("Error listening for incoming connections");
        return EXIT_FAILURE;
    }

    // Accept an incoming connection
    int client_socket = accept(server_socket, NULL, NULL);
    if (client_socket < 0)
    {
        perror("Error accepting incoming connection");
        return EXIT_FAILURE;
    }

    // Send a welcome message to the client
    char *welcome_message = "Welcome to my server! I'm so glad you could join me.";
    if (send(client_socket, welcome_message, strlen(welcome_message), 0) < 0)
    {
        perror("Error sending welcome message");
        return EXIT_FAILURE;
    }

    // Receive a message from the client
    char buffer[256];
    int bytes_received = recv(client_socket, buffer, sizeof(buffer), 0);
    if (bytes_received < 0)
    {
        perror("Error receiving message from client");
        return EXIT_FAILURE;
    }

    // Print the message from the client
    printf("Message from client: %s\n", buffer);

    // Send a goodbye message to the client
    char *goodbye_message = "Goodbye! It was lovely chatting with you.";
    if (send(client_socket, goodbye_message, strlen(goodbye_message), 0) < 0)
    {
        perror("Error sending goodbye message");
        return EXIT_FAILURE;
    }

    // Close the client socket
    close(client_socket);

    // Close the server socket
    close(server_socket);

    return EXIT_SUCCESS;
}