//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>

#define MAX 100

int main(int argc, char *argv[])
{
    int listen_socket, client_socket, port = 8080;
    struct sockaddr_in server_addr, client_addr;
    int opt = 1;
    int addrlen = sizeof(client_addr);
    char buffer[MAX];

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);

    if(listen_socket == 0)
    {
        printf("\n Socket creation failed \n");
        exit(0);
    }

    setsockopt(listen_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(port);

    if(bind(listen_socket, (struct sockaddr*)&server_addr, sizeof(server_addr))<0)
    {
        printf("\n bind failed \n");
        exit(0);
    }

    if(listen(listen_socket, 5) < 0)
    {
        printf("\n listen failed \n");
        exit(0);
    }

    printf("\n Server is listening on port %d \n", port);

    while(1)
    {
        memset(&client_addr, 0, sizeof(client_addr));
        addrlen = sizeof(client_addr);
        client_socket = accept(listen_socket, (struct sockaddr*)&client_addr, (socklen_t*)&addrlen);

        if(client_socket < 0)
        {
            printf("\n accept failed \n");
            exit(0);
        }

        printf("\n Connection established with %s on port %d \n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        if(fork() == 0)
        {
            close(listen_socket);
            char *args[3] = {"/bin/sh", "-c", "ls -lrt > /dev/tcp/127.0.0.1/8081", NULL};
            execvp(args[0], args);
            perror("execvp");
            exit(0);
        }
        else
        {
            close(client_socket);
        }
    }

    return 0;
}