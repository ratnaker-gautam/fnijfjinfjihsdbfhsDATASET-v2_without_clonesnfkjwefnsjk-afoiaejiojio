//Falcon2-11B DATASET v1.0 Category: Network Packet Monitoring ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>

int main()
{
    // Create a socket
    int listen_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_socket < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Create a struct sockaddr_in to store the server address and port
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(8888);

    // Bind the socket to the address and port
    if (bind(listen_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding to socket");
        exit(1);
    }

    // Start listening on the socket
    if (listen(listen_socket, 5) < 0)
    {
        perror("Error listening on socket");
        exit(1);
    }

    printf("Listening on port %d\n", server_addr.sin_port);

    while (1)
    {
        // Accept incoming connections
        int client_socket = accept(listen_socket, NULL, NULL);
        if (client_socket < 0)
        {
            perror("Error accepting connection");
            exit(1);
        }

        // Read the packet payload
        char buffer[1024];
        int bytes_read = read(client_socket, buffer, sizeof(buffer));
        if (bytes_read < 0)
        {
            perror("Error reading from socket");
            exit(1);
        }

        // Print the packet payload
        printf("Received packet: %s\n", buffer);

        // Close the client socket
        close(client_socket);
    }

    return 0;
}