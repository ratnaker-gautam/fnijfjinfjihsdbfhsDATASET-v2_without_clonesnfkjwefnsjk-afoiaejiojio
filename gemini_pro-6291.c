//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: Cyberpunk
#include <stdio.h> // I/O functions
#include <stdlib.h> // EXIT_SUCCESS, EXIT_FAILURE
#include <unistd.h> // Close, read, write
#include <sys/socket.h> // Socket functions
#include <netinet/in.h> // Socket address structures
#include <arpa/inet.h> // htons, htonl

// Max input buffer size
#define MAX_BUFFER_SIZE 1024

int main()
{
    int server_socket, client_socket, client_addr_len;

    // Address and port of the server
    struct sockaddr_in server_address = {
        .sin_family = AF_INET,
        .sin_port = htons(8080),
        .sin_addr.s_addr = htonl(INADDR_ANY)
    };

    // Address of the client
    struct sockaddr_in client_address;

    // Create a server socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    // Check if the socket was created successfully
    if (server_socket < 0)
    {
        perror("Failed to create server socket");
        return EXIT_FAILURE;
    }

    // Bind the socket to the server address
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0)
    {
        perror("Failed to bind server socket");
        close(server_socket);
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(server_socket, 1) < 0)
    {
        perror("Failed to listen for incoming connections");
        close(server_socket);
        return EXIT_FAILURE;
    }

    // Accept a connection from a client
    client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_addr_len);

    // Check if the client was connected successfully
    if (client_socket < 0)
    {
        perror("Failed to accept client connection");
        close(server_socket);
        return EXIT_FAILURE;
    }

    // Input buffer
    char input[MAX_BUFFER_SIZE];

    // Main loop
    while (1)
    {
        // Prompt the client for input
        if (write(client_socket, ">>> ", 4) < 0)
        {
            perror("Failed to send prompt to client");
            break;
        }

        // Read the client's input
        ssize_t bytes_read = read(client_socket, input, MAX_BUFFER_SIZE - 1);

        // Check if the client closed the connection
        if (bytes_read == 0)
        {
            printf("Client closed the connection\n");
            break;
        }
        else if (bytes_read < 0)
        {
            perror("Failed to read client's input");
            break;
        }

        // Terminate the input string
        input[bytes_read] = '\0';

        // Process the client's input
        if (strcmp(input, "exit") == 0)
        {
            // Client requested to exit
            break;
        }
        else
        {
            // Echo the client's input back to them
            if (write(client_socket, input, bytes_read) < 0)
            {
                perror("Failed to echo client's input");
                break;
            }
        }
    }

    // Close the client socket
    close(client_socket);

    // Close the server socket
    close(server_socket);

    return EXIT_SUCCESS;
}