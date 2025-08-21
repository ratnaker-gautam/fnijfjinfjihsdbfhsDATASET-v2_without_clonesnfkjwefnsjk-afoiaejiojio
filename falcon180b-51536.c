//Falcon-180B DATASET v1.0 Category: Networking ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define TRUE 1
#define FALSE 0
#define BACKLOG 10
#define MAX_LINE 1024
#define PORT 8080

int main(int argc, char* argv[])
{
    int listen_socket, client_socket, sockopt = TRUE;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size = sizeof(client_addr);

    // Create socket
    listen_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_socket == -1)
    {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set socket options
    if (setsockopt(listen_socket, SOL_SOCKET, SO_REUSEADDR, (char*)&sockopt, sizeof(sockopt)) == -1)
    {
        printf("Error setting socket option\n");
        exit(1);
    }

    // Bind socket to localhost and port
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);
    if (bind(listen_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1)
    {
        printf("Error binding socket\n");
        exit(1);
    }

    // Listen on socket
    if (listen(listen_socket, BACKLOG) == -1)
    {
        printf("Error listening on socket\n");
        exit(1);
    }

    while (TRUE)
    {
        // Accept a connection
        client_socket = accept(listen_socket, (struct sockaddr*)&client_addr, &addr_size);
        if (client_socket == -1)
        {
            printf("Error accepting connection\n");
            exit(1);
        }

        // Receive data from client
        char buffer[MAX_LINE];
        memset(buffer, 0, MAX_LINE);
        if (recv(client_socket, buffer, MAX_LINE, 0) == -1)
        {
            printf("Error receiving data\n");
            exit(1);
        }

        // Send data back to client
        if (send(client_socket, buffer, strlen(buffer), 0) == -1)
        {
            printf("Error sending data\n");
            exit(1);
        }

        // Close client socket
        close(client_socket);
    }

    return 0;
}