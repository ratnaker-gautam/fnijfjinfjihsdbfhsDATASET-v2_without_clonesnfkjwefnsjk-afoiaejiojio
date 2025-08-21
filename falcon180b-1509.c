//Falcon-180B DATASET v1.0 Category: Networking ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <time.h>

#define BUFFER_SIZE 1024

int main()
{
    int listen_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];
    int addrlen;
    int opt = 1;

    // create socket
    if ((listen_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0)
    {
        printf("Error creating socket\n");
        exit(1);
    }

    // set options on socket
    if (setsockopt(listen_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)))
    {
        printf("Error setting options on socket\n");
        exit(1);
    }

    // set up server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // bind socket to address
    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        printf("Error binding socket\n");
        exit(1);
    }

    // listen for incoming connections
    if (listen(listen_socket, 5) < 0)
    {
        printf("Error listening on socket\n");
        exit(1);
    }

    printf("Server is listening on port 8080\n");

    while (1)
    {
        // accept incoming connection
        addrlen = sizeof(client_addr);
        if ((client_socket = accept(listen_socket, (struct sockaddr *)&client_addr, &addrlen)) < 0)
        {
            printf("Error accepting connection\n");
            exit(1);
        }

        printf("Connection accepted from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // receive data from client
        memset(buffer, 0, BUFFER_SIZE);
        if (recv(client_socket, buffer, BUFFER_SIZE, 0) <= 0)
        {
            printf("Error receiving data from client\n");
            exit(1);
        }

        printf("Received data: %s\n", buffer);

        // send data to client
        strcpy(buffer, "Server received your message");
        send(client_socket, buffer, strlen(buffer), 0);

        // close client socket
        close(client_socket);
    }

    return 0;
}