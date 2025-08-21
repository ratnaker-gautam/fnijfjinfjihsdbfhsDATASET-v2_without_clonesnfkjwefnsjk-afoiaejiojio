//Falcon2-11B DATASET v1.0 Category: Networking ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char *argv[])
{
    int server_fd, new_socket, bytes_read;
    struct sockaddr_in server_address, client_address;
    char buffer[1024];

    // Create a socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1)
    {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up server address
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(5000);

    // Bind socket to address
    if (bind(server_fd, (struct sockaddr *)&server_address, sizeof(server_address)) == -1)
    {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_fd, 3) == -1)
    {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    // Accept connection from client
    while (1)
    {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&client_address, (socklen_t*)&bytes_read)) == -1)
        {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        // Receive data from client
        if ((bytes_read = recv(new_socket, buffer, sizeof(buffer), 0)) <= 0)
        {
            perror("Recv failed");
            exit(EXIT_FAILURE);
        }

        // Send data back to client
        if (send(new_socket, buffer, bytes_read, 0) == -1)
        {
            perror("Send failed");
            exit(EXIT_FAILURE);
        }

        // Close connection
        close(new_socket);
    }

    close(server_fd);
    return 0;
}