//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: dynamic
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
    int server_socket, client_socket[MAX_CLIENTS], client_socket_count = 0;
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];
    char buffer[BUFFER_SIZE];
    pthread_t thread_id[MAX_CLIENTS];

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1)
    {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr));
    listen(server_socket, 3);

    printf("Server is listening on port 8080\n");

    while (1)
    {
        socklen_t client_addr_size;
        for (int i = 0; i < MAX_CLIENTS; i++)
        {
            if (client_socket[i] == -1)
            {
                client_addr_size = sizeof(client_addr[i]);
                client_socket[i] = accept(server_socket, (struct sockaddr *)&client_addr[i], &client_addr_size);
                if (client_socket[i]!= -1)
                {
                    printf("Client %d connected\n", i+1);
                    client_socket_count++;
                }
            }
        }

        if (client_socket_count > 0)
        {
            for (int i = 0; i < MAX_CLIENTS; i++)
            {
                if (client_socket[i]!= -1)
                {
                    memset(buffer, 0, BUFFER_SIZE);
                    int bytes_received = recv(client_socket[i], buffer, BUFFER_SIZE, 0);
                    if (bytes_received <= 0)
                    {
                        close(client_socket[i]);
                        client_socket[i] = -1;
                        client_socket_count--;
                        printf("Client %d disconnected\n", i+1);
                    }
                    else
                    {
                        buffer[bytes_received] = '\0';
                        printf("Client %d sent: %s", i+1, buffer);
                    }
                }
            }
        }
    }

    return 0;
}