//LLAMA2-13B DATASET v1.0 Category: Simple Web Server ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define PORT 8080

int main(void)
{
    int sock, cli_sock;
    struct sockaddr_in server, client;
    socklen_t clilen = sizeof(client);
    char buffer[256];
    int bytes_read, bytes_written;

    // Create the server socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0)
    {
        perror("Socket creation failed");
        exit(1);
    }

    // Set address and port number
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the server socket
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0)
    {
        perror("Bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0)
    {
        perror("Listen failed");
        exit(1);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1)
    {
        // Accept an incoming connection
        if ((cli_sock = accept(sock, (struct sockaddr *)&client, &clilen)) < 0)
        {
            perror("Accept failed");
            exit(1);
        }

        printf("Connection accepted from client IP address %s and port %d...\n",
               inet_ntoa(client.sin_addr), ntohs(client.sin_port));

        // Read data from the client
        bytes_read = read(cli_sock, buffer, 256);
        if (bytes_read < 0)
        {
            perror("Read failed");
            exit(1);
        }
        printf("Received message from client: %s\n", buffer);

        // Send a response back to the client
        strcpy(buffer, "Hello, client!");
        bytes_written = write(cli_sock, buffer, strlen(buffer));
        if (bytes_written < 0)
        {
            perror("Write failed");
            exit(1);
        }

        printf("Message sent to client: %s\n", buffer);

        // Close the client socket
        close(cli_sock);
    }

    return 0;
}