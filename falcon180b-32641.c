//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BACKLOG 10

void error_handling(char *message);

int main(int argc, char *argv[])
{
    int listen_socket, client_socket, valread, sd;
    struct sockaddr_in address;
    char buffer[1025];

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);

    if(listen_socket == -1)
    {
        printf("socket failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if(bind(listen_socket, (struct sockaddr *)&address, sizeof(address))<0)
    {
        printf("bind failed");
        exit(EXIT_FAILURE);
    }

    if(listen(listen_socket, BACKLOG) < 0)
    {
        printf("listen");
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d\n", PORT);

    while(1)
    {
        sd = accept(listen_socket, (struct sockaddr *)&address, sizeof(address));

        if(sd < 0)
        {
            printf("accept");
            exit(EXIT_FAILURE);
        }

        printf("New connection, socket descriptor is %d\n", sd);

        valread = read(sd, buffer, 1024);

        if(valread <= 0)
        {
            printf("Error reading from socket");
            exit(EXIT_FAILURE);
        }

        buffer[valread] = '\0';

        printf("Message from client : %s\n", buffer);

        send(sd, "Message received", strlen("Message received"), 0);

        close(sd);
    }

    return 0;
}

void error_handling(char *message)
{
    perror(message);
    exit(1);
}