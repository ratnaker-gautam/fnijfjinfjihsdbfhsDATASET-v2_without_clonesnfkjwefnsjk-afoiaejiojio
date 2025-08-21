//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <unistd.h>
#include <sys/socket.h>

int main()
{
    int sockfd, newsockfd, port, i, j, clientlen;
    char buffer[1024];
    struct sockaddr_in server_addr, client_addr;

    // Shock me with this port scanner
    for (port = 1; port <= 65535; port++)
    {
        sockfd = socket(AF_INET, SOCK_STREAM, htons(port));
        if (sockfd < 0)
        {
            perror("Error creating socket");
            exit(1);
        }

        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(port);
        server_addr.sin_addr.s_addr = htons(INADDR_ANY);

        if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
        {
            perror("Error binding socket");
            close(sockfd);
            continue;
        }

        printf("Port %d is open!\n", port);

        // Shock me with this client connection
        clientlen = sizeof(client_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);
        if (newsockfd < 0)
        {
            perror("Error accepting connection");
            close(sockfd);
            continue;
        }

        // Shock me with this data transfer
        i = read(newsockfd, buffer, 1024);
        if (i < 0)
        {
            perror("Error reading data");
            close(newsockfd);
            continue;
        }

        printf("Received data: %s\n", buffer);

        j = write(newsockfd, buffer, i);
        if (j < 0)
        {
            perror("Error writing data");
            close(newsockfd);
            continue;
        }

        close(newsockfd);
    }

    return 0;
}