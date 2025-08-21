//Falcon-180B DATASET v1.0 Category: Networking ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define MAX 1024

int main(int argc, char *argv[])
{
    int listen_socket, client_socket, addrlen, new_socket, valread, sd;
    struct sockaddr_in server, client;
    char buffer[MAX];
    char *message = "HELLO CLIENT!";

    if( (listen_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0)
    {
        perror("socket failed");
        exit(1);
    }

    puts("SOCKET CREATED");

    if( setsockopt(listen_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, (char *)&valread, sizeof(int)) < 0 )
    {
        perror("setsockopt");
        exit(1);
    }

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons( PORT );

    if( bind(listen_socket, (struct sockaddr *)&server, sizeof(server)) < 0 )
    {
        perror("bind failed");
        exit(1);
    }

    puts("BINDING DONE");

    if( listen(listen_socket, 3) < 0 )
    {
        perror("listen");
        exit(1);
    }

    puts("LISTENING...");

    while( TRUE )
    {
        addrlen = sizeof(client);
        if( (new_socket = accept(listen_socket, (struct sockaddr *)&client, (socklen_t*)&addrlen)) < 0 )
        {
            perror("accept");
            exit(1);
        }

        send(new_socket, message, strlen(message), 0 );
        close(new_socket);
    }

    return 0;
}