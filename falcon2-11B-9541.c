//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define MAX_LENGTH 256

int main(int argc, char *argv[])
{
    // Create a socket
    int listen_fd, conn_fd;
    struct sockaddr_in serv_addr;
    int addrlen = sizeof(serv_addr);

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd < 0)
    {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    // Set up server address
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8888);
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    // Allow reuse of the port
    int optval = 1;
    if (setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(int)) < 0)
    {
        perror("Error setting socket option");
        exit(EXIT_FAILURE);
    }

    // Bind the socket to the address
    if (bind(listen_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("Error binding socket");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(listen_fd, 5) < 0)
    {
        perror("Error listening on socket");
        exit(EXIT_FAILURE);
    }

    // Accept incoming connections
    while (1)
    {
        conn_fd = accept(listen_fd, (struct sockaddr *)&serv_addr, (socklen_t*)&addrlen);
        if (conn_fd < 0)
        {
            perror("Error accepting connection");
            exit(EXIT_FAILURE);
        }

        printf("Connected by %s\n", inet_ntoa(serv_addr.sin_addr));

        // Handle incoming requests
        char buffer[MAX_LENGTH];
        int nbytes = read(conn_fd, buffer, MAX_LENGTH);
        if (nbytes < 0)
        {
            perror("Error reading from socket");
            exit(EXIT_FAILURE);
        }

        // Send back a response
        buffer[nbytes] = '\0';
        write(conn_fd, "Hello, world!\n", 13);
        printf("Sent response: %s\n", buffer);

        // Close the connection
        close(conn_fd);
    }

    close(listen_fd);
    return 0;
}