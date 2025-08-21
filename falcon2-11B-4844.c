//Falcon2-11B DATASET v1.0 Category: Network Topology Mapper ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

#define MAX_BUFFER_SIZE 512

int main()
{
    int server_socket, client_socket, bytes_sent, bytes_received, num_connections;
    struct sockaddr_in server_addr, client_addr;
    char buffer[MAX_BUFFER_SIZE];
    int port_number = 5000;

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0)
    {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &port_number, sizeof(port_number)))
    {
        perror("Error setting socket options");
        exit(EXIT_FAILURE);
    }

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding socket");
        exit(EXIT_FAILURE);
    }

    if (listen(server_socket, 5) < 0)
    {
        perror("Error listening on socket");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d\n", port_number);

    while (1)
    {
        if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, (socklen_t*)&num_connections)) < 0)
        {
            perror("Error accepting client connection");
            exit(EXIT_FAILURE);
        }

        printf("New client connected: %s\n", inet_ntoa(client_addr.sin_addr));

        while (1)
        {
            if (recv(client_socket, buffer, MAX_BUFFER_SIZE, 0) <= 0)
            {
                printf("Client disconnected\n");
                break;
            }

            printf("Received: %s\n", buffer);

            bytes_sent = send(client_socket, buffer, strlen(buffer), 0);
            bytes_received = recv(client_socket, buffer, MAX_BUFFER_SIZE, 0);

            printf("Sent: %d bytes\nReceived: %d bytes\n", bytes_sent, bytes_received);
        }

        close(client_socket);
    }

    close(server_socket);
    return 0;
}