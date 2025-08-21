//Code Llama-13B DATASET v1.0 Category: Networking ; Style: irregular
/*
 * A unique C Networking example program in an irregular style
 *
 * This program creates a server that listens for incoming connections on port 1234.
 * When a client connects, it sends a message to the client and then closes the connection.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

int main(void)
{
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[256];

    /* Create a socket for the server */
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket");
        exit(1);
    }

    /* Set the address and port for the server */
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(1234);

    /* Bind the socket to the address and port */
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    /* Listen for incoming connections */
    if (listen(server_fd, 3) < 0) {
        perror("listen");
        exit(1);
    }

    printf("Server listening on port %d\n", 1234);

    while (1) {
        /* Accept an incoming connection */
        client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
        if (client_fd < 0) {
            perror("accept");
            exit(1);
        }

        /* Receive a message from the client */
        recv(client_fd, buffer, sizeof(buffer), 0);

        /* Send a message to the client */
        send(client_fd, "Hello, client!", 13, 0);

        /* Close the connection */
        close(client_fd);
    }

    return 0;
}