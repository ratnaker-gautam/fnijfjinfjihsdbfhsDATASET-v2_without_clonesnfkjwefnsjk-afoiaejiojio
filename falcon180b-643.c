//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX 100

int main(int argc, char *argv[])
{
    int listen_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    int addrlen = sizeof(client_addr);
    char buffer[MAX];

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_socket == -1)
    {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1)
    {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(listen_socket, 5) == -1)
    {
        printf("Error listening on socket\n");
        exit(1);
    }

    while (1)
    {
        client_socket = accept(listen_socket, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen);

        if (client_socket == -1)
        {
            printf("Error accepting connection\n");
            exit(1);
        }

        printf("Connection accepted from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (1)
        {
            memset(buffer, 0, MAX);

            if (recv(client_socket, buffer, MAX, 0) <= 0)
            {
                printf("Error receiving data\n");
                exit(1);
            }

            printf("Received data: %s\n", buffer);

            if (strcmp(buffer, "bye") == 0)
            {
                break;
            }

            send(client_socket, buffer, strlen(buffer), 0);
        }

        close(client_socket);
    }

    close(listen_socket);

    return 0;
}