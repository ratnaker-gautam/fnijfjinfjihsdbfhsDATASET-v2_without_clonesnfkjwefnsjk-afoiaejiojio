//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: immersive
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<unistd.h>
#include<fcntl.h>

#define PORT 8080
#define BACKLOG 10

int main(int argc, char *argv[])
{
    int listen_fd, conn_fd;
    struct sockaddr_in server_addr, client_addr;
    int addrlen = sizeof(client_addr);
    char buffer[1024];

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_fd == -1)
    {
        printf("Error creating socket\n");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1)
    {
        printf("Error binding to port\n");
        return 1;
    }

    if (listen(listen_fd, BACKLOG) == -1)
    {
        printf("Error listening\n");
        return 1;
    }

    printf("Server listening on port %d\n", PORT);

    while (1)
    {
        conn_fd = accept(listen_fd, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen);

        if (conn_fd == -1)
        {
            printf("Error accepting connection\n");
            continue;
        }

        printf("Connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (1)
        {
            bzero(buffer, 1024);

            if (recv(conn_fd, buffer, 1024, 0) <= 0)
            {
                printf("Client disconnected\n");
                break;
            }

            printf("Received message: %s\n", buffer);

            if (send(conn_fd, buffer, strlen(buffer), 0)!= strlen(buffer))
            {
                printf("Error sending message\n");
                break;
            }
        }

        close(conn_fd);
    }

    close(listen_fd);
    return 0;
}