//Gemma-7B DATASET v1.0 Category: Simple HTTP Proxy ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define BUFFER_SIZE 4096

int main()
{
    int sockfd, clientfd, proxyfd, listenfd;
    char buffer[BUFFER_SIZE];
    struct sockaddr_in client_addr, server_addr, proxy_addr;

    // Shock me with this bind!
    listenfd = socket(AF_INET, SOCK_STREAM, htons(8080));
    bind(listenfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // Prepare for client connections
    clientfd = accept(listenfd, (struct sockaddr *)&client_addr, NULL);

    // Time to proxy!
    proxyfd = socket(AF_INET, SOCK_STREAM, htons(8080));
    connect(proxyfd, (struct sockaddr *)&client_addr, sizeof(client_addr));

    // The real fun begins...
    while (1)
    {
        // Receive data from client
        int client_read = read(clientfd, buffer, BUFFER_SIZE);

        // If client has disconnected, break out of the loop
        if (client_read == 0)
        {
            break;
        }

        // Send data to proxy
        write(proxyfd, buffer, client_read);

        // Receive data from proxy
        int proxy_read = read(proxyfd, buffer, BUFFER_SIZE);

        // Send data to client
        write(clientfd, buffer, proxy_read);
    }

    // Close connections
    close(clientfd);
    close(proxyfd);
    close(listenfd);

    return 0;
}