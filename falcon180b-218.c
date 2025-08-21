//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define BUFFER_SIZE 1024

int main(int argc, char *argv[])
{
    int server_socket, client_socket, new_socket;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0)
    {
        printf("Error creating socket.\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        printf("Error binding socket.\n");
        exit(2);
    }

    if (listen(server_socket, BACKLOG) < 0)
    {
        printf("Error listening on socket.\n");
        exit(3);
    }

    printf("Server is listening on port %d...\n", PORT);

    while (TRUE)
    {
        socklen_t addr_size;
        if ((new_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_size)) < 0)
        {
            printf("Error accepting connection.\n");
            exit(4);
        }

        printf("New client connected.\n");

        while (TRUE)
        {
            memset(buffer, 0, BUFFER_SIZE);
            if (recv(new_socket, buffer, BUFFER_SIZE, 0) <= 0)
            {
                printf("Client disconnected.\n");
                close(new_socket);
                break;
            }

            printf("Received message: %s", buffer);

            if (send(new_socket, buffer, strlen(buffer), 0) <= 0)
            {
                printf("Error sending message.\n");
                close(new_socket);
                break;
            }
        }
    }

    close(server_socket);
    return 0;
}