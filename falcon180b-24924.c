//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define BUFFER_SIZE 4096

int main(int argc, char **argv)
{
    int listen_sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];
    int sock_opt = 1;
    int addrlen = sizeof(struct sockaddr_in);

    // Create socket
    listen_sock = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_sock < 0)
    {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set socket options
    setsockopt(listen_sock, SOL_SOCKET, SO_REUSEADDR, &sock_opt, sizeof(sock_opt));

    // Initialize server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind socket to address
    if (bind(listen_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        printf("Error binding socket\n");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(listen_sock, 10) < 0)
    {
        printf("Error listening on socket\n");
        exit(1);
    }

    while (1)
    {
        // Accept incoming connection
        client_sock = accept(listen_sock, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen);

        if (client_sock < 0)
        {
            printf("Error accepting connection\n");
            exit(1);
        }

        // Loop through incoming data and send to server
        while (1)
        {
            memset(buffer, 0, BUFFER_SIZE);

            if (recv(client_sock, buffer, BUFFER_SIZE, 0) <= 0)
            {
                printf("Connection closed\n");
                break;
            }

            send(client_sock, buffer, strlen(buffer), 0);
        }

        // Close client socket
        close(client_sock);
    }

    return 0;
}