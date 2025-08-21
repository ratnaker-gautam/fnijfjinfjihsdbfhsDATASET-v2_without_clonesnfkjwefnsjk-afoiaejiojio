//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main()
{
    // Create a socket
    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == -1)
    {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set the socket options
    int opt = 1;
    if (setsockopt(socket_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) == -1)
    {
        perror("setsockopt");
        return EXIT_FAILURE;
    }

    // Bind the socket to an address
    struct sockaddr_in address;
    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(8080);
    if (bind(socket_fd, (struct sockaddr *)&address, sizeof(address)) == -1)
    {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for connections
    if (listen(socket_fd, 3) == -1)
    {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Accept a connection
    struct sockaddr_in client_address;
    socklen_t client_address_len = sizeof(client_address);
    int client_fd = accept(socket_fd, (struct sockaddr *)&client_address, &client_address_len);
    if (client_fd == -1)
    {
        perror("accept");
        return EXIT_FAILURE;
    }

    // Read the request from the client
    char buffer[1024];
    memset(buffer, 0, sizeof(buffer));
    if (read(client_fd, buffer, sizeof(buffer)) == -1)
    {
        perror("read");
        return EXIT_FAILURE;
    }

    // Parse the request
    char *method = strtok(buffer, " ");
    char *path = strtok(NULL, " ");
    char *version = strtok(NULL, "\r\n");

    // Prepare the response
    char response[1024];
    memset(response, 0, sizeof(response));
    sprintf(response, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<html><body><h1>Thank you for connecting!</h1></body></html>");

    // Send the response to the client
    if (write(client_fd, response, strlen(response)) == -1)
    {
        perror("write");
        return EXIT_FAILURE;
    }

    // Close the connection
    close(client_fd);
    close(socket_fd);

    return EXIT_SUCCESS;
}