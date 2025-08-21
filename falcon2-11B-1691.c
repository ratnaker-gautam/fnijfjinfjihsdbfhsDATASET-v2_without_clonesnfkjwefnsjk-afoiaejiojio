//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: intelligent
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <stdlib.h>

int main()
{
    int server_fd, new_socket, valread;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];

    // Create a socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0)
    {
        perror("Error in creating socket");
        exit(1);
    }

    // Bind the socket to an address and port
    bzero((char *) &server_addr, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(10000);

    if (bind(server_fd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error in binding socket");
        exit(1);
    }

    listen(server_fd, 5);

    while (1)
    {
        // Accept incoming connections
        new_socket = accept(server_fd, (struct sockaddr *) &client_addr, (socklen_t *) &valread);
        if (new_socket < 0)
        {
            perror("Error in accepting connection");
            exit(1);
        }

        bzero(buffer, 1024);
        valread = recv(new_socket, buffer, 1024, 0);

        printf("Received message from client: %s\n", buffer);
        printf("Sending response back to client: %s\n", "Hello, client!");
        send(new_socket, "Hello, client!", strlen("Hello, client!") + 1, 0);

        close(new_socket);
    }

    close(server_fd);
    return 0;
}