//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: intelligent
/*
 * Example Socket Programming in C
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main()
{
    // Create a socket
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1)
    {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Define the server address and port
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    // Bind the socket to the address and port
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1)
    {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_fd, 3) == -1)
    {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    // Accept incoming connections
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    int client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
    if (client_fd == -1)
    {
        perror("Accepting failed");
        exit(EXIT_FAILURE);
    }

    // Read and write data to the client
    char buffer[256];
    while (1)
    {
        // Read data from the client
        int bytes_read = read(client_fd, buffer, sizeof(buffer));
        if (bytes_read == -1)
        {
            perror("Reading failed");
            exit(EXIT_FAILURE);
        }

        // Write data to the client
        int bytes_written = write(client_fd, buffer, bytes_read);
        if (bytes_written == -1)
        {
            perror("Writing failed");
            exit(EXIT_FAILURE);
        }
    }

    // Close the socket
    close(server_fd);

    return 0;
}