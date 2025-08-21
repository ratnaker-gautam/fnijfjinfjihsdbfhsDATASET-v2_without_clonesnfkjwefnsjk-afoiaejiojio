//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BACKLOG 10
#define MAX_CLIENTS 10
#define BUFFER_SIZE 2048

int main(int argc, char *argv[])
{
    int server_socket, client_socket[MAX_CLIENTS], max_socket, addrlen, new_socket;
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];
    char buffer[BUFFER_SIZE];
    int opt = 1;

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0)
    {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set options on socket
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)))
    {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    // Set server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind socket to address
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for connections
    if (listen(server_socket, BACKLOG) < 0)
    {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d\n", PORT);

    addrlen = sizeof(client_addr[0]);
    max_socket = server_socket;

    for (;;)
    {
        // Accept a new connection
        if ((new_socket = accept(server_socket, (struct sockaddr *)&client_addr[0], (socklen_t*)&addrlen)) < 0)
        {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        if (new_socket > max_socket)
        {
            max_socket = new_socket;
        }

        printf("New connection from %s:%d\n", inet_ntoa(client_addr[0].sin_addr), ntohs(client_addr[0].sin_port));

        for (int i = 0; i < MAX_CLIENTS; i++)
        {
            if (client_socket[i] == 0)
            {
                client_socket[i] = new_socket;
                break;
            }
        }
    }

    close(server_socket);
    return 0;
}