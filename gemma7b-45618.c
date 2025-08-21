//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define MAX_Clients 5

int main()
{
    int sockfd, clientfd[MAX_Clients], newsockfd, port = 8080, clients = 0;
    char buf[1024], client_name[256];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(port));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    listen(sockfd, MAX_Clients);

    // Accept clients
    while (clients < MAX_Clients)
    {
        newsockfd = accept(sockfd, NULL, NULL);
        if (newsockfd < 0)
        {
            perror("Error accepting client");
            continue;
        }

        // Get client name
        getpeername(newsockfd, client_name, sizeof(client_name));

        // Welcome client
        fprintf(stderr, "Client %s connected.\n", client_name);

        // Send and receive data
        while (1)
        {
            // Receive data
            memset(buf, 0, 1024);
            int bytes_read = recv(newsockfd, buf, 1024, 0);

            // If client has disconnected
            if (bytes_read == 0)
            {
                fprintf(stderr, "Client %s disconnected.\n", client_name);
                break;
            }

            // Send data back to client
            send(newsockfd, buf, bytes_read, 0);
        }

        // Close client socket
        close(newsockfd);

        // Increment number of clients
        clients++;
    }

    // Close the server socket
    close(sockfd);

    return 0;
}