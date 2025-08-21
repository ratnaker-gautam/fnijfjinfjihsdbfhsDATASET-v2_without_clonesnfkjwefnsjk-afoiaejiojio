//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <netinet/in.h>

#define TRUE 1
#define FALSE 0
#define PORT 8888
#define BACKLOG 10
#define MAX_LINE 1024

int main(int argc, char *argv[])
{
    int listen_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_size;
    char buffer[MAX_LINE];
    int opt = TRUE;

    if (argc!= 2)
    {
        printf("Usage: %s <IP Address>\n", argv[0]);
        return 1;
    }

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_socket == 0)
    {
        printf("Socket creation failed.\n");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr(argv[1]);

    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        printf("Bind failed.\n");
        return 1;
    }

    if (listen(listen_socket, BACKLOG) < 0)
    {
        printf("Listen failed.\n");
        return 1;
    }

    while (opt)
    {
        client_size = sizeof(client_addr);
        client_socket = accept(listen_socket, (struct sockaddr *)&client_addr, &client_size);
        if (client_socket < 0)
        {
            printf("Accept failed.\n");
            continue;
        }

        printf("Connection accepted from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (1)
        {
            memset(buffer, 0, MAX_LINE);
            if (recv(client_socket, buffer, MAX_LINE, 0) <= 0)
            {
                printf("Disconnected from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
                break;
            }

            printf("Message from %s:%d - %s", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port), buffer);

            if (send(client_socket, buffer, strlen(buffer), 0)!= strlen(buffer))
            {
                printf("Send failed.\n");
                break;
            }
        }

        close(client_socket);
    }

    close(listen_socket);
    return 0;
}