//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <arpa/inet.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define MAX_MESSAGE_SIZE 1024

int main(int argc, char *argv[])
{
    int server_socket, client_socket, addrlen;
    struct sockaddr_in server_addr, client_addr;
    char message[MAX_MESSAGE_SIZE];
    int opt = TRUE;

    if(argc!= 2)
    {
        printf("Usage: %s <IP Address>\n", argv[0]);
        return 1;
    }

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if(server_socket == -1)
    {
        printf("Error creating socket\n");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

    if(bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1)
    {
        printf("Error binding socket\n");
        return 1;
    }

    if(listen(server_socket, BACKLOG) == -1)
    {
        printf("Error listening on socket\n");
        return 1;
    }

    while(opt)
    {
        addrlen = sizeof(client_addr);
        client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &addrlen);
        if(client_socket == -1)
        {
            printf("Error accepting connection\n");
            continue;
        }

        printf("Connection accepted from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while(TRUE)
        {
            memset(message, 0, MAX_MESSAGE_SIZE);
            if(recv(client_socket, message, MAX_MESSAGE_SIZE, 0) == 0)
            {
                printf("Client disconnected\n");
                break;
            }

            printf("Received message: %s\n", message);

            if(send(client_socket, message, strlen(message), 0) == -1)
            {
                printf("Error sending message\n");
                break;
            }
        }

        close(client_socket);
    }

    close(server_socket);
    return 0;
}