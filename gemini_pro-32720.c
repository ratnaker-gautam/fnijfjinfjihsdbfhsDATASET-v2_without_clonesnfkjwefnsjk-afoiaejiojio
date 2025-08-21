//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main()
{
    int server_fd, new_socket, valread;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[1024] = {0};

    // Creating a socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == 0)
    {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Configuring the server address
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(8080);

    // Binding the socket to the address
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0)
    {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Listening for connections
    if (listen(server_fd, 3) < 0)
    {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    // Accepting connections
    new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t *)&addrlen);
    if (new_socket < 0)
    {
        perror("Accept failed");
        exit(EXIT_FAILURE);
    }

    // Reading from the client
    valread = read(new_socket, buffer, 1024);
    if (valread < 0)
    {
        perror("Read failed");
        exit(EXIT_FAILURE);
    }

    // Printing the message from the client
    printf("Message from the client: %s\n", buffer);

    // Sending a message to the client
    const char *message = "Hello from the server!";
    send(new_socket, message, strlen(message), 0);

    // Closing the sockets
    close(new_socket);
    close(server_fd);

    return 0;
}