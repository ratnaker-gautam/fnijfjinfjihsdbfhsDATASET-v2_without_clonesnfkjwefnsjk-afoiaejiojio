//Falcon-180B DATASET v1.0 Category: Firewall ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <netinet/in.h>
#include <netdb.h>

#define BUFFER_SIZE 1024
#define PORT 8080
#define IP "127.0.0.1"

int main(int argc, char *argv[])
{
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];
    int addrlen = sizeof(struct sockaddr_in);
    char *message = "For never was a story of more woe than this of Juliet and her Romeo.\n";

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1)
    {
        printf("Error creating socket");
        exit(1);
    }

    // Set server address
    memset(&server_addr, 0, sizeof(struct sockaddr_in));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, IP, &server_addr.sin_addr);

    // Bind socket to address
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(struct sockaddr_in)) == -1)
    {
        printf("Error binding socket");
        exit(1);
    }

    // Listen for connections
    if (listen(server_socket, 3) == -1)
    {
        printf("Error listening on socket");
        exit(1);
    }

    while (1)
    {
        // Accept incoming connection
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen);
        if (client_socket == -1)
        {
            printf("Error accepting connection");
            exit(1);
        }

        // Send message to client
        send(client_socket, message, strlen(message), 0);

        // Close client socket
        close(client_socket);
    }

    return 0;
}