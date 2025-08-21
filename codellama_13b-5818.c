//Code Llama-13B DATASET v1.0 Category: Client Server Application ; Style: irregular
/*
 *  unique_c_client_server_app.c
 *  A unique C client-server application example program in an irregular style.
 *
 *  Created by [Your Name] on [Today's Date].
 *  Copyright [Your Name] 2023. All rights reserved.
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define BUF_SIZE 1024
#define SERVER_PORT 3000
#define MAX_CONNECTIONS 5

void error(const char *msg)
{
    perror(msg);
    exit(1);
}

int main(int argc, char *argv[])
{
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[BUF_SIZE];

    // Create the server socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0)
    {
        error("socket() failed");
    }

    // Setup the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(SERVER_PORT);

    // Bind the server socket to the address
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        error("bind() failed");
    }

    // Listen for incoming connections
    if (listen(server_fd, MAX_CONNECTIONS) < 0)
    {
        error("listen() failed");
    }

    printf("Server listening on port %d\n", SERVER_PORT);

    while (1)
    {
        // Accept an incoming connection
        if ((client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len)) < 0)
        {
            error("accept() failed");
        }

        // Read data from the client
        read(client_fd, buffer, BUF_SIZE);
        printf("Client sent: %s\n", buffer);

        // Send data to the client
        char *message = "Hello, client!";
        write(client_fd, message, strlen(message));
        printf("Sent: %s\n", message);

        // Close the client socket
        close(client_fd);
    }

    return 0;
}