//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BACKLOG 10

void error_handling(char *message);

int main(int argc, char *argv[])
{
    int listen_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    int addrlen;
    char buffer[1024];

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_socket == -1)
    {
        error_handling("socket failed");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1)
    {
        error_handling("bind failed");
        exit(1);
    }

    if (listen(listen_socket, BACKLOG) == -1)
    {
        error_handling("listen failed");
        exit(1);
    }

    printf("Server is listening on port %d\n", PORT);

    while (1)
    {
        addrlen = sizeof(client_addr);
        client_socket = accept(listen_socket, (struct sockaddr *)&client_addr, &addrlen);

        if (client_socket == -1)
        {
            error_handling("accept failed");
            exit(1);
        }

        printf("Client connected with address %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (1)
        {
            memset(buffer, 0, sizeof(buffer));
            if (recv(client_socket, buffer, sizeof(buffer), 0) <= 0)
            {
                error_handling("recv failed");
                exit(1);
            }

            printf("Client sent message: %s\n", buffer);

            if (send(client_socket, buffer, strlen(buffer), 0) <= 0)
            {
                error_handling("send failed");
                exit(1);
            }

            if (strcmp(buffer, "bye") == 0)
            {
                printf("Client disconnected\n");
                close(client_socket);
                break;
            }
        }
    }

    close(listen_socket);
    return 0;
}

void error_handling(char *message)
{
    perror(message);
    exit(1);
}