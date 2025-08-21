//Falcon-180B DATASET v1.0 Category: Chat server ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/time.h>

#define TRUE   1
#define FALSE  0
#define PORT 8080
#define BACKLOG 3
#define BUFF_SIZE 1024

int main(int argc, char *argv[])
{
    int listen_socket, client_socket, addrlen;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFF_SIZE];
    int opt = TRUE;
    socklen_t client_size;

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_socket == -1)
    {
        printf("Error creating socket\n");
        exit(EXIT_FAILURE);
    }

    setsockopt(listen_socket, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        printf("Error binding socket\n");
        exit(EXIT_FAILURE);
    }

    if (listen(listen_socket, BACKLOG) < 0)
    {
        printf("Error listening on socket\n");
        exit(EXIT_FAILURE);
    }

    while (TRUE)
    {
        client_size = sizeof(client_addr);
        client_socket = accept(listen_socket, (struct sockaddr *)&client_addr, &client_size);

        if (client_socket == -1)
        {
            printf("Error accepting connection\n");
            exit(EXIT_FAILURE);
        }

        printf("Client connected with IP address: %s and port number: %d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (TRUE)
        {
            memset(buffer, 0, BUFF_SIZE);

            if (recv(client_socket, buffer, BUFF_SIZE, 0) <= 0)
            {
                printf("Error receiving data\n");
                exit(EXIT_FAILURE);
            }

            printf("Received message: %s", buffer);

            if (strcmp(buffer, "bye") == 0)
            {
                printf("Client disconnected\n");
                break;
            }

            send(client_socket, buffer, strlen(buffer), 0);
        }

        close(client_socket);
    }

    close(listen_socket);

    return 0;
}