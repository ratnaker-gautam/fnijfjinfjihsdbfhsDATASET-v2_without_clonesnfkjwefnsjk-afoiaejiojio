//Gemma-7B DATASET v1.0 Category: Simple HTTP Proxy ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <netdb.h>

#define BUFFER_SIZE 4096

int main()
{
    int sockfd, newsockfd, clientfd, port, listenfd, i, n, recv_len, send_len;
    char buffer[BUFFER_SIZE];
    struct sockaddr_in client_addr;
    struct sockaddr_in server_addr;

    listenfd = socket(AF_INET, SOCK_STREAM, htons(8080));
    if (listenfd < 0)
    {
        perror("Error listening on port");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    bind(listenfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    while (1)
    {
        newsockfd = accept(listenfd, (struct sockaddr *)&client_addr, NULL);
        if (newsockfd < 0)
        {
            perror("Error accepting connection");
            continue;
        }

        clientfd = socket(AF_INET, SOCK_STREAM, htons(8080));
        if (clientfd < 0)
        {
            perror("Error creating client socket");
            close(newsockfd);
            continue;
        }

        printf("Client connected: %s:%d\n", client_addr.sin_addr.s_addr, client_addr.sin_port);

        // Proxy the request to the server
        while (1)
        {
            recv_len = recv(newsockfd, buffer, BUFFER_SIZE, 0);
            if (recv_len > 0)
            {
                send_len = send(clientfd, buffer, recv_len, 0);
                if (send_len < 0)
                {
                    perror("Error sending data");
                    break;
                }
            }
            else if (recv_len == 0)
            {
                break;
            }
            else
            {
                perror("Error receiving data");
                break;
            }
        }

        close(clientfd);
        close(newsockfd);
    }

    return 0;
}