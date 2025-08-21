//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENTS 10
#define PORT 8080
#define BACKLOG 5

int main(int argc, char *argv[])
{
    int master_socket, addrlen, new_socket, client_socket[MAX_CLIENTS], max_clients = 0, activity, i, valread, sd;
    struct sockaddr_in address;
    char buffer[1024]; // buffer to hold incoming data

    // create socket
    if ((master_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0)
    {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // set the options on the socket
    if (setsockopt(master_socket, SOL_SOCKET, SO_REUSEADDR, (char *)&activity,
                sizeof(activity)) < 0)
    {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons( PORT );

    // bind the socket to an address and port
    if (bind(master_socket, (struct sockaddr *)&address, sizeof(address))<0)
    {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // listen for incoming connections
    if (listen(master_socket, BACKLOG) < 0)
    {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    addrlen = sizeof(address);
    puts("Waiting for connections...");

    while(1)
    {
        // accept a new connection
        if ((new_socket = accept(master_socket, (struct sockaddr *)&address, (socklen_t*)&addrlen))<0)
        {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        puts("New connection");

        // add the new socket to the list of clients
        for (i = 0; i < MAX_CLIENTS; i++)
        {
            if (client_socket[i] == 0)
            {
                client_socket[i] = new_socket;
                break;
            }
        }

        max_clients++;
    }

    // close the master socket
    close(master_socket);

    return 0;
}