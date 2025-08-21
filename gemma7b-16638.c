//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: multivariable
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>

#define PORT_START 1
#define PORT_END 65535

int main()
{
    int sockfd, port, client_sockfd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];

    for (port = PORT_START; port <= PORT_END; port++)
    {
        sockfd = socket(AF_INET, SOCK_STREAM, htons(port));
        if (sockfd < 0)
        {
            perror("Error creating socket");
            continue;
        }

        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(port);
        server_addr.sin_addr.s_addr = INADDR_ANY;

        if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
        {
            perror("Error binding socket");
            close(sockfd);
            continue;
        }

        printf("Listening on port %d...\n", port);

        client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
        if (client_sockfd < 0)
        {
            perror("Error accepting connection");
            close(sockfd);
            continue;
        }

        printf("Client connected from %s:%d\n", inet_ntoa(client_addr.sin_addr), client_addr.sin_port);

        memset(buffer, 0, 1024);
        recv(client_sockfd, buffer, 1024, 0);
        printf("Received: %s\n", buffer);

        send(client_sockfd, buffer, 1024, 0);
        close(client_sockfd);
        close(sockfd);
    }

    return 0;
}