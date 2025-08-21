//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define TRUE   1
#define FALSE  0
#define PORT 8080
#define BACKLOG 10

void error_handling(char* message);

int main(int argc, char *argv[])
{
    int listen_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    int opt = TRUE;
    int addrlen = sizeof(client_addr);

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);

    if(listen_socket == -1)
    {
        error_handling("socket failed");
        exit(EXIT_FAILURE);
    }

    if(setsockopt(listen_socket, SOL_SOCKET, SO_REUSEADDR, (char*)&opt, sizeof(opt)))
    {
        error_handling("setsockopt");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    if(bind(listen_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0)
    {
        error_handling("bind failed");
        exit(EXIT_FAILURE);
    }

    if(listen(listen_socket, BACKLOG) < 0)
    {
        error_handling("listen");
        exit(EXIT_FAILURE);
    }

    while(TRUE)
    {
        client_socket = accept(listen_socket, (struct sockaddr*)&client_addr, (socklen_t*)&addrlen);

        if(client_socket < 0)
        {
            error_handling("accept");
            exit(EXIT_FAILURE);
        }

        char buffer[1024];
        memset(buffer, '\0', 1024);
        send(client_socket, "Welcome to the server!", strlen("Welcome to the server!"), 0);
        recv(client_socket, buffer, 1024, 0);
        printf("Client Message: %s\n", buffer);
        close(client_socket);
    }

    return 0;
}

void error_handling(char* message)
{
    perror(message);
    exit(EXIT_FAILURE);
}