//Falcon-180B DATASET v1.0 Category: Chat server ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define BUFFER_SIZE 1024

int main(int argc, char *argv[])
{
    int listen_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];
    int addr_len;
    int opt = TRUE;

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_socket == -1)
    {
        printf("Error creating socket.\n");
        exit(1);
    }

    setsockopt(listen_socket, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1)
    {
        printf("Error binding socket.\n");
        exit(1);
    }

    if (listen(listen_socket, BACKLOG) == -1)
    {
        printf("Error listening on socket.\n");
        exit(1);
    }

    while (TRUE)
    {
        addr_len = sizeof(client_addr);
        client_socket = accept(listen_socket, (struct sockaddr *)&client_addr, &addr_len);

        if (client_socket == -1)
        {
            printf("Error accepting connection.\n");
            exit(1);
        }

        printf("Connection accepted from %s:%d.\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (TRUE)
        {
            memset(buffer, 0, BUFFER_SIZE);

            if (recv(client_socket, buffer, BUFFER_SIZE, 0) == 0)
            {
                printf("Client disconnected.\n");
                break;
            }

            printf("Received message: %s", buffer);

            if (send(client_socket, buffer, strlen(buffer), 0) == -1)
            {
                printf("Error sending message.\n");
                break;
            }
        }

        close(client_socket);
    }

    close(listen_socket);

    return 0;
}