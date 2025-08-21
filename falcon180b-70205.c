//Falcon-180B DATASET v1.0 Category: Chat server ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <time.h>

#define TRUE    1
#define FALSE   0
#define PORT    8080
#define BACKLOG 10
#define BUFFER_SIZE 1024

int main()
{
    int listen_fd, conn_fd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];
    int addrlen = sizeof(client_addr);
    int opt = TRUE;

    if ((listen_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0)
    {
        perror("socket");
        exit(1);
    }

    if (setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt)))
    {
        perror("setsockopt");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("bind");
        exit(1);
    }

    if (listen(listen_fd, BACKLOG) < 0)
    {
        perror("listen");
        exit(1);
    }

    printf("Server is listening on port %d\n", PORT);

    while(TRUE)
    {
        if ((conn_fd = accept(listen_fd, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen)) < 0)
        {
            perror("accept");
            exit(1);
        }

        printf("Connection accepted from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while(TRUE)
        {
            memset(buffer, 0, BUFFER_SIZE);

            if (recv(conn_fd, buffer, BUFFER_SIZE, 0) <= 0)
            {
                printf("Client disconnected\n");
                break;
            }

            printf("Received message: %s", buffer);

            if (send(conn_fd, buffer, strlen(buffer), 0) <= 0)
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