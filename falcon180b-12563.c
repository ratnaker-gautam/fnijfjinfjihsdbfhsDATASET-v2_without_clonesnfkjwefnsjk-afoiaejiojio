//Falcon-180B DATASET v1.0 Category: Networking ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BACKLOG 5
#define BUFFER_SIZE 1024

void error_handling(char *message);

int main(int argc, char *argv[])
{
    int listen_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_size;
    char buffer[BUFFER_SIZE];

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_socket == -1)
    {
        error_handling("socket failed");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));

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

    while (1)
    {
        client_size = sizeof(client_addr);
        client_socket = accept(listen_socket, (struct sockaddr *)&client_addr, &client_size);

        if (client_socket == -1)
        {
            error_handling("accept failed");
            exit(1);
        }

        printf("Client connected with IP: %s and Port: %d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (1)
        {
            memset(buffer, 0, BUFFER_SIZE);

            if (recv(client_socket, buffer, BUFFER_SIZE, 0) <= 0)
            {
                error_handling("recv failed");
                exit(1);
            }

            printf("Client message: %s\n", buffer);

            if (send(client_socket, buffer, strlen(buffer), 0) <= 0)
            {
                error_handling("send failed");
                exit(1);
            }
        }

        close(client_socket);
    }

    close(listen_socket);

    return 0;
}

void error_handling(char *message)
{
    perror(message);
    exit(1);
}