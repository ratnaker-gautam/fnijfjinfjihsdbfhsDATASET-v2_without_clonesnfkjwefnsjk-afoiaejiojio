//Falcon-180B DATASET v1.0 Category: Error handling ; Style: multiplayer
#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<string.h>
#include<errno.h>

#define PORT 8080
#define MAX 1024

void error_handling(char* message);

int main(int argc, char *argv[])
{
    int listen_socket, client_socket, new_socket, valread, sender_socket;
    struct sockaddr_in server_addr, client_addr;
    char buffer[MAX];
    int opt = 1;
    int addrlen = sizeof(client_addr);

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);

    if(listen_socket == -1)
    {
        error_handling("socket failed");
        exit(1);
    }

    if(setsockopt(listen_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt)))
    {
        error_handling("setsockopt failed");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if(bind(listen_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0)
    {
        error_handling("bind failed");
        exit(1);
    }

    if(listen(listen_socket, 5) < 0)
    {
        error_handling("listen failed");
        exit(1);
    }

    while(1)
    {
        new_socket = accept(listen_socket, (struct sockaddr*)&client_addr, (socklen_t*)&addrlen);

        if(new_socket < 0)
        {
            error_handling("accept failed");
            exit(1);
        }

        send(new_socket, "Welcome to the server", strlen("Welcome to the server"), 0);

        while((valread = recv(new_socket, buffer, MAX, 0)) > 0)
        {
            send(sender_socket, buffer, strlen(buffer), 0);
        }

        close(new_socket);
    }

    return 0;
}

void error_handling(char* message)
{
    perror(message);
    exit(1);
}