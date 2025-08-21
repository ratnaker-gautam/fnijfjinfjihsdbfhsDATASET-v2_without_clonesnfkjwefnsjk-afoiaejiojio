//Falcon2-11B DATASET v1.0 Category: Port Scanner ; Style: sophisticated
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char *argv[])
{
    // Check if the right number of arguments were given
    if (argc!= 2)
    {
        fprintf(stderr, "Usage: %s <target_ip>\n", argv[0]);
        return 1;
    }

    // Create a socket
    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == -1)
    {
        perror("Failed to create socket");
        return 1;
    }

    // Create an INADDR_ANY address for the socket
    struct sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_port = htons(0);
    address.sin_addr.s_addr = htonl(INADDR_ANY);

    // Set up the socket options
    int on = 1;
    setsockopt(socket_fd, SOL_SOCKET, SO_REUSEADDR, &on, sizeof(on));

    // Bind the socket to the address
    if (bind(socket_fd, (struct sockaddr *)&address, sizeof(address)) == -1)
    {
        perror("Failed to bind socket");
        return 1;
    }

    // Listen for connections
    if (listen(socket_fd, 5) == -1)
    {
        perror("Failed to listen on socket");
        return 1;
    }

    // Accept incoming connections
    struct sockaddr_in client_address;
    socklen_t client_len = sizeof(client_address);
    int client_fd = accept(socket_fd, (struct sockaddr *)&client_address, &client_len);
    if (client_fd == -1)
    {
        perror("Failed to accept connection");
        return 1;
    }

    // Close the connection
    close(client_fd);

    // Clean up
    close(socket_fd);

    return 0;
}