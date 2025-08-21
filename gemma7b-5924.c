//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>

#define MAX_CLIENTS 10

int main()
{
    int sockfd, clientfd[MAX_CLIENTS], i, n, max_clients = 0;
    struct sockaddr_in serv_addr, client_addr;
    char buffer[1024];

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(8080));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Listen for clients
    listen(sockfd, MAX_CLIENTS);

    // Client connection loop
    while (1)
    {
        // Accept client connection
        clientfd[max_clients] = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
        if (clientfd[max_clients] < 0)
        {
            perror("Error accepting client connection");
            exit(1);
        }

        // Client information
        printf("Client connected: %s:%d\n", client_addr.sin_addr.s_addr, client_addr.sin_port);

        // Client communication
        n = read(clientfd[max_clients], buffer, 1024);
        if (n > 0)
        {
            printf("Client message: %s\n", buffer);
        }

        // Send a response
        write(clientfd[max_clients], "Hello, client!", 16);

        // Close client connection
        close(clientfd[max_clients]);

        // Increment maximum number of clients
        max_clients++;

        // Break if client disconnects
        if (n == 0)
        {
            break;
        }
    }

    // Close socket
    close(sockfd);

    return 0;
}