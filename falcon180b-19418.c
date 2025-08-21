//Falcon-180B DATASET v1.0 Category: Chat server ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>

#define TRUE   1
#define FALSE  0
#define PORT 8888

int main(int argc, char *argv[])
{
    int listen_socket, client_socket, opt = TRUE;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_size = sizeof(client_addr);
    char buffer[1024];

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);

    if(listen_socket == -1)
    {
        perror("socket failed");
        exit(1);
    }

    if(setsockopt(listen_socket, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt)))
    {
        perror("setsockopt");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    if(bind(listen_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1)
    {
        perror("bind failed");
        exit(1);
    }

    if(listen(listen_socket, 3) == -1)
    {
        perror("listen");
        exit(1);
    }

    printf("Server is running on port %d\n", PORT);

    while(TRUE)
    {
        memset(buffer, 0, sizeof(buffer));
        client_addr_size = sizeof(client_addr);

        if((client_socket = accept(listen_socket, (struct sockaddr*)&client_addr, (socklen_t*)&client_addr_size)) == -1)
        {
            perror("accept");
            exit(1);
        }

        printf("New client connected\n");

        while(TRUE)
        {
            if(recv(client_socket, buffer, 1024, 0) <= 0)
            {
                printf("Client disconnected\n");
                close(client_socket);
                break;
            }

            printf("Received message : %s", buffer);

            if(send(client_socket, buffer, strlen(buffer), 0)!= strlen(buffer))
            {
                printf("Send failed");
                exit(1);
            }
        }
    }

    return 0;
}