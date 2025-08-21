//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <pthread.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CONNECTIONS 5

int main()
{
    int server_socket_fd, new_socket_fd, n;
    struct sockaddr_in server_address, client_address;
    int addrlen = sizeof(struct sockaddr_in);
    char buffer[1024];

    if ( (server_socket_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0 )
    {
        perror("ERROR opening socket");
        exit(1);
    }

    memset((char *)&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(1234);

    if ( bind(server_socket_fd, (struct sockaddr *)&server_address, sizeof(server_address)) < 0 )
    {
        perror("ERROR on binding");
        exit(1);
    }

    if ( listen(server_socket_fd, MAX_CONNECTIONS) < 0 )
    {
        perror("ERROR on listening");
        exit(1);
    }

    while (1)
    {
        if ( (new_socket_fd = accept(server_socket_fd, (struct sockaddr *)&client_address, (socklen_t*)&addrlen)) < 0 )
        {
            perror("ERROR on accepting");
            exit(1);
        }

        printf("New connection from %s\n", inet_ntoa(client_address.sin_addr));

        if ( (n = recv(new_socket_fd, buffer, sizeof(buffer), 0)) < 0 )
        {
            perror("ERROR reading from socket");
            exit(1);
        }

        printf("Received: %s\n", buffer);

        if ( (n = send(new_socket_fd, "Thank you for connecting to the server!", sizeof(buffer), 0)) < 0 )
        {
            perror("ERROR writing to socket");
            exit(1);
        }

        close(new_socket_fd);
    }

    close(server_socket_fd);
    return 0;
}