//Falcon-180B DATASET v1.0 Category: Chat server ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main(int argc, char *argv[])
{
    int server_socket;
    struct sockaddr_in server_addr;
    int client_socket[MAX_CLIENTS];
    int client_addrlen;
    struct sockaddr_in client_addr[MAX_CLIENTS];

    memset(client_addr, 0, sizeof(client_addr));

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1)
    {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(12345);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1)
    {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(server_socket, MAX_CLIENTS) == -1)
    {
        printf("Error listening on socket\n");
        exit(1);
    }

    printf("Server started on port 12345\n");

    while (1)
    {
        client_addrlen = sizeof(struct sockaddr_in);
        if ((client_socket[0] = accept(server_socket, (struct sockaddr *)&client_addr[0], &client_addrlen)) == -1)
        {
            printf("Error accepting connection\n");
            exit(1);
        }

        printf("Client connected: %s:%d\n", inet_ntoa(client_addr[0].sin_addr), ntohs(client_addr[0].sin_port));

        for (int i = 1; i < MAX_CLIENTS; i++)
        {
            if (client_socket[i] == -1)
            {
                client_socket[i] = client_socket[0];
                client_addr[i] = client_addr[0];
                printf("Client connection moved to slot %d\n", i);
                break;
            }
        }
    }

    return 0;
}